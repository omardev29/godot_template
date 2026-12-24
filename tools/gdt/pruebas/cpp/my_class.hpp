#pragma once
using namespace godot;

class MyClass : public Node2D
{
public:
    void _create() override { UtilityFunctions::print("create"); }
    void _destroy() override {}

    // Methods (Gets Exposed to Engine)
    int MyFunction(Dictionary data) { return data.size() * 1000; }

    double score_get() { return playerScore; }
    void score_set(double val) { playerScore = val; MyCustomSignal(this); }

    void _process(double delta) {} /* code } */

    [[Group("Player Settings")]] String playerName = "Untitled";
    [[Password]] String playerPassword = "KrabbyPattyFormula";
    [[Items("Rookie,Pro,Diamond")]] int playerClass = 0;
    [[Setter("score_set")]] [[Getter("score_get")]] int playerScore = 0;
    [[Range("0,100")]] float playerMana = 42.5f;
    [[Storage]] int playerID = 0x0001;

    [[Signal]] void MyCustomSignal(Node2D* node) {}

private:
    void MyInternalFunction() { UtilityFunctions::print("x"); }
    int isPlayerReady = 0;
};
