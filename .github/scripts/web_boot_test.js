// web_boot_test.js — carga el juego exportado a Web en un Chromium headless real
// y comprueba que arranca de verdad.
//
// POR QUÉ NO BASTA CON LA VERIFICACIÓN ESTÁTICA: que index.html, el .wasm y el .pck
// existan no dice nada sobre si el módulo WebAssembly instancia, si el .pck se puede
// leer (magic headers de Godot Secure incluidos) o si el motor llega a pintar. Eso
// solo se sabe ejecutándolo en un navegador.
//
// Uso: node web_boot_test.js <url>

const { chromium } = require('playwright');

const URL = process.argv[2];
if (!URL) {
  console.error('uso: node web_boot_test.js <url>');
  process.exit(1);
}

// Ruido conocido e inofensivo en CI: sin GPU real, sin audio, sin gamepad.
const BENIGN = [
  /WebGL/i, /GPU/i, /SwiftShader/i, /fallback/i,
  /AudioContext/i, /audio/i, /autoplay/i,
  /gamepad/i, /vsync/i, /favicon/i,
  /Failed to load resource.*favicon/i,
];
const isBenign = (t) => BENIGN.some((r) => r.test(t));

(async () => {
  const browser = await chromium.launch({
    args: ['--no-sandbox', '--use-gl=swiftshader', '--enable-unsafe-swiftshader'],
  });
  const page = await browser.newPage();

  const consoleErrors = [];
  const pageErrors = [];
  const failedRequests = [];
  const allLogs = [];

  page.on('console', (m) => {
    const t = m.text();
    allLogs.push(`[${m.type()}] ${t}`);
    if (m.type() === 'error' && !isBenign(t)) consoleErrors.push(t);
  });
  page.on('pageerror', (e) => pageErrors.push(String(e)));
  page.on('requestfailed', (r) => {
    const u = r.url();
    if (!isBenign(u)) failedRequests.push(`${u} — ${r.failure()?.errorText}`);
  });

  let exitCode = 0;
  const fail = (msg) => { console.error(`::error::${msg}`); exitCode = 1; };

  try {
    console.log(`Cargando ${URL}`);
    const resp = await page.goto(URL, { waitUntil: 'domcontentloaded', timeout: 60000 });
    if (!resp || !resp.ok()) fail(`La página devolvió ${resp ? resp.status() : 'sin respuesta'}`);

    // El shell de Godot crea un <canvas>. Si no aparece, el HTML no es el correcto.
    await page.waitForSelector('canvas', { timeout: 60000 });
    console.log('  ✅ <canvas> presente');

    // Dar tiempo real a descargar el .wasm + .pck e inicializar el motor.
    // 45 s es holgado para un runner de CI sin GPU.
    await page.waitForTimeout(45000);

    // Señal de que el motor arrancó: el canvas tiene tamaño de render asignado.
    // Un canvas de 0x0 significa que Godot nunca llegó a configurar el viewport.
    const size = await page.evaluate(() => {
      const c = document.querySelector('canvas');
      return c ? { w: c.width, h: c.height } : null;
    });
    if (!size) {
      fail('No hay <canvas> tras la espera');
    } else if (size.w === 0 || size.h === 0) {
      fail(`El canvas es ${size.w}x${size.h}: el motor no llegó a inicializar el viewport`);
    } else {
      console.log(`  ✅ canvas ${size.w}x${size.h} — el motor inicializó el render`);
    }

    // Godot expone su runtime en window.Engine cuando el shell ha cargado.
    const hasEngine = await page.evaluate(() => typeof window.Engine !== 'undefined');
    console.log(hasEngine
      ? '  ✅ window.Engine definido (shell de Godot cargado)'
      : '  ⚠️  window.Engine no está definido');

    if (pageErrors.length) {
      fail(`${pageErrors.length} excepción(es) JS no capturadas:`);
      pageErrors.slice(0, 5).forEach((e) => console.error(`    ${e}`));
    }
    if (consoleErrors.length) {
      fail(`${consoleErrors.length} error(es) de consola no benignos:`);
      consoleErrors.slice(0, 10).forEach((e) => console.error(`    ${e}`));
    }
    if (failedRequests.length) {
      fail(`${failedRequests.length} petición(es) fallidas (¿falta el .pck o el .wasm?):`);
      failedRequests.slice(0, 10).forEach((e) => console.error(`    ${e}`));
    }

    // Captura para inspección humana cuando algo va mal.
    await page.screenshot({ path: 'web-boot.png' }).catch(() => {});
  } catch (e) {
    fail(`Excepción durante el test: ${e.message}`);
  } finally {
    console.log('\n───── consola del navegador (últimas 40 líneas) ─────');
    allLogs.slice(-40).forEach((l) => console.log(`  ${l}`));
    await browser.close();
  }

  console.log(exitCode === 0 ? '\n✅ WEB OK — el juego carga y arranca en el navegador'
                             : '\n❌ WEB FALLIDO');
  process.exit(exitCode);
})();
