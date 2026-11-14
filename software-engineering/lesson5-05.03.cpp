
// 05.03

#include <print>
#include <string>
#include <vector>

class Unit {
public:
	std::string name;
	int hp = 0;
	int dmg = 0;
};

class UnitBuilder {
	Unit* unit;
public:
	UnitBuilder() : unit(new Unit) {}
	UnitBuilder& name(const std::string& n) { unit->name = n; return *this; }
	UnitBuilder& hp(int h) { unit->hp = h; return *this; }
	UnitBuilder& dmg(int d) { unit->dmg = d; return *this; }
	Unit* get() { return unit; }
};

class Component {
public:
	virtual ~Component() = default;
	virtual void attack() = 0;
};

class Warrior : public Component {
	Unit* unit;
public:
	explicit Warrior(Unit* u) : unit(u) {}
	void attack() override { std::print("{} атакует, урон {}\n", unit->name, unit->dmg); }
};

class Squad : public Component {
	std::vector<Component*> troops;
public:
	void add(Component* c) { troops.push_back(c); }
	void attack() override {
		for (Component* c : troops)
			c->attack();
	}
};

class Turn {
public:
	virtual ~Turn() = default;
	void run() {
		start();
		action();
		finish();
	}
	virtual void start() { std::print("-- начало хода --\n"); }
	virtual void action() = 0;
	void finish() { std::print("-- конец хода --\n"); }
};

class BattleTurn : public Turn {
	Component* army;
public:
	explicit BattleTurn(Component* a) : army(a) {}
	void action() override { army->attack(); }
};

int main() {
	Unit* archer = UnitBuilder().name("Лучник").hp(80).dmg(15).get();
	Unit* knight = UnitBuilder().name("Рыцарь").hp(150).dmg(30).get();

	Warrior w1(archer);
	Warrior w2(knight);
	Squad squad;
	squad.add(&w1);
	squad.add(&w2);

	BattleTurn turn(&squad);
	turn.run();

	delete archer;
	delete knight;
	return 0;
}
