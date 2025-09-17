#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_ANIMALS = 100;

class GrassEater {
protected:
    int weight;
    bool life;

public:
    GrassEater(int w) {
        weight = w;
        life = true;
    }

    virtual void EatGrass() {
        if (life) {
            weight = weight + 10;
            cout << "GrassEater::EatGrass(), new weight = " << weight << "\n";
        }
    }

    int GetWeight() {
        return weight;
    }

    bool IsAlive() {
        return life;
    }

    void Die() {
        life = false;
    }

    virtual ~GrassEater() {}
};

class MeatEater {
protected:
    int power;

public:
    MeatEater(int p) {
        power = p;
    }

    virtual void Eat(GrassEater* g) {
        if (!g->IsAlive()) {
            cout << "MeatEater::Eat(), found dead grass eater\n";
            return;
        }

        if (power > g->GetWeight()) {
            cout << "MeatEater::Eat(), grass eater was eaten\n";
            power += 10;
            g->Die();
        }
        else {
            cout << "MeatEater::Eat(), grass eater too strong\n";
            power -= 10;
        }
    }

    int GetPower() {
        return power;
    }

    virtual ~MeatEater() {}
};

class Wildebeest : public GrassEater {
public:
    Wildebeest() : GrassEater(40) {}

    void EatGrass() override {
        GrassEater::EatGrass();
        cout << "Wildebeest::EatGrass()\n";
    }
};

class Bison : public GrassEater {
public:
    Bison() : GrassEater(60) {}

    void EatGrass() override {
        GrassEater::EatGrass();
        cout << "Bison::EatGrass()\n";
    }
};

class Lion : public MeatEater {
public:
    Lion() : MeatEater(50) {}

    void Eat(GrassEater* g) override {
        MeatEater::Eat(g);
        cout << "Lion::Eat()\n";
    }
};

class Wolf : public MeatEater {
public:
    Wolf() : MeatEater(40) {}

    void Eat(GrassEater* g) override {
        MeatEater::Eat(g);
        cout << "Wolf::Eat()\n";
    }
};

class Continent {
public:
    virtual GrassEater* SpawnGrassEater() = 0;
    virtual MeatEater* SpawnMeatEater() = 0;
    virtual ~Continent() {}
};

class Africa : public Continent {
public:
    GrassEater* SpawnGrassEater() override {
        cout << "Africa::SpawnGrassEater()\n";
        return new Wildebeest();
    }

    MeatEater* SpawnMeatEater() override {
        cout << "Africa::SpawnMeatEater()\n";
        return new Lion();
    }
};

class NorthAmerica : public Continent {
public:
    GrassEater* SpawnGrassEater() override {
        cout << "NorthAmerica::SpawnGrassEater()\n";
        return new Bison();
    }

    MeatEater* SpawnMeatEater() override {
        cout << "NorthAmerica::SpawnMeatEater()\n";
        return new Wolf();
    }
};

class AnimalPlace {
    Continent* continent;
    GrassEater* grassEaters[MAX_ANIMALS];
    MeatEater* meatEaters[MAX_ANIMALS];
    int grassCount;
    int meatCount;

public:
    AnimalPlace(Continent* c) {
        continent = c;
        grassCount = 0;
        meatCount = 0;
    }

    void SpawnPlace(int nGrass, int nMeat) {
        for (int i = 0; i < nGrass && grassCount < MAX_ANIMALS; i++) {
            grassEaters[grassCount++] = continent->SpawnGrassEater();
        }
        for (int i = 0; i < nMeat && meatCount < MAX_ANIMALS; i++) {
            meatEaters[meatCount++] = continent->SpawnMeatEater();
        }
    }

    void MealsGrassEaters() {
        for (int i = 0; i < grassCount; i++) {
            grassEaters[i]->EatGrass();
        }
    }

    void HungryMeatEaters() {
        for (int i = 0; i < meatCount; i++) {
            if (grassCount > 0) {
                GrassEater* g = grassEaters[rand() % grassCount];
                meatEaters[i]->Eat(g);
            }
        }
    }

    ~AnimalPlace() {
        for (int i = 0; i < grassCount; i++) delete grassEaters[i];
        for (int i = 0; i < meatCount; i++) delete meatEaters[i];
    }
};

int main() {
    srand(static_cast<unsigned>(time(0)));

    Africa africa;
    NorthAmerica america;

    cout << "--- Africa ---\n";
    AnimalPlace place1(&africa);
    place1.SpawnPlace(5, 2);
    place1.MealsGrassEaters();
    place1.HungryMeatEaters();

    cout << "\n--- North America ---\n";
    AnimalPlace place2(&america);
    place2.SpawnPlace(5, 2);
    place2.MealsGrassEaters();
    place2.HungryMeatEaters();

    return 0;
}
