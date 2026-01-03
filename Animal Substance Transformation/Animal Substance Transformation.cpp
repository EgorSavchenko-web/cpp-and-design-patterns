#include <iostream>
#include <vector>
#include <memory>
#include <sstream>
#include <string>
#include <algorithm>
#include <map>
#include <utility>


using namespace std;


class ContainerRegistry;
ContainerRegistry* gCR = nullptr; // Global pointer to the ContainerRegistry singleton

// Base Animal class with common attributes and virtual methods
class Animal {
protected:
    string name;
    int daysLived;
public:
    Animal(const string &n, int d) : name(n), daysLived(d) { }
    virtual ~Animal() = default;
    int getDaysLived() const { return daysLived; }
    string getName() const { return name; }
    void setDaysLived(int d) { daysLived = d; }
    virtual void sayName() const {
        cout << "My name is " << name << ", days lived: " << daysLived << "\n";
    }
    virtual void attack(Animal &other) {
        cout << getClassName() << " is attacking" << "\n";
    }
    virtual unique_ptr<Animal> applySubstance() = 0; // Pure virtual method for transformation
    virtual unique_ptr<Animal> removeSubstance() { return nullptr; } // Default implementation returns null
    virtual bool isDead() const { return daysLived >= 11; } // Default death threshold
    virtual string getClassName() const = 0; // Pure virtual method for type identification
    bool operator<(const Animal &other) const { // Comparison operator for sorting
        if(daysLived == other.daysLived)
            return name < other.name;
        return daysLived < other.daysLived;
    }
};

// Basic animal types
class Mouse : public Animal {
public:
    Mouse(const string &n, int d) : Animal(n, d) { }
    unique_ptr<Animal> applySubstance() override;
    string getClassName() const override { return "Mouse"; }
};

class Fish : public Animal {
public:
    Fish(const string &n, int d) : Animal(n, d) { }
    unique_ptr<Animal> applySubstance() override;
    string getClassName() const override { return "Fish"; }
};

class Bird : public Animal {
public:
    Bird(const string &n, int d) : Animal(n, d) { }
    unique_ptr<Animal> applySubstance() override;
    string getClassName() const override { return "Bird"; }
};

// Enhanced animal types with additional capabilities
class BetterMouse : public Animal {
public:
    BetterMouse(const string &n, int d) : Animal(n, d) { }
    unique_ptr<Animal> applySubstance() override;
    unique_ptr<Animal> removeSubstance() override; // Override to enable transformation back
    string getClassName() const override { return "BetterMouse"; }
};

class BetterFish : public Animal {
public:
    BetterFish(const string &n, int d) : Animal(n, d) { }
    unique_ptr<Animal> applySubstance() override;
    unique_ptr<Animal> removeSubstance() override;
    string getClassName() const override { return "BetterFish"; }
};

class BetterBird : public Animal {
public:
    BetterBird(const string &n, int d) : Animal(n, d) { }
    unique_ptr<Animal> applySubstance() override;
    unique_ptr<Animal> removeSubstance() override;
    string getClassName() const override { return "BetterBird"; }
};

// Special monster type with different lifecycle rules
class Monster : public Animal {
public:
    Monster(const string &n) : Animal(n, 1) { }
    unique_ptr<Animal> applySubstance() override { return nullptr; } // Cannot transform further
    string getClassName() const override { return "Monster"; }
    bool isDead() const override { return daysLived > 1; } // Different death threshold
};

// Transformation implementations - basic to enhanced types
unique_ptr<Animal> Mouse::applySubstance() {
    return make_unique<BetterMouse>(name, (daysLived + 1) / 2);
}
unique_ptr<Animal> Fish::applySubstance() {
    return make_unique<BetterFish>(name, (daysLived + 1) / 2);
}
unique_ptr<Animal> Bird::applySubstance() {
    return make_unique<BetterBird>(name, (daysLived + 1) / 2);
}

// Enhanced types transform to monsters
unique_ptr<Animal> BetterMouse::applySubstance() {
    return make_unique<Monster>(name);
}
unique_ptr<Animal> BetterFish::applySubstance() {
    return make_unique<Monster>(name);
}
unique_ptr<Animal> BetterBird::applySubstance() {
    return make_unique<Monster>(name);
}

// Reverse transformations - enhanced to basic types
unique_ptr<Animal> BetterMouse::removeSubstance() {
    return make_unique<Mouse>(name, daysLived * 2);
}
unique_ptr<Animal> BetterFish::removeSubstance() {
    return make_unique<Fish>(name, daysLived * 2);
}
unique_ptr<Animal> BetterBird::removeSubstance() {
    return make_unique<Bird>(name, daysLived * 2);
}

// Abstract container interface for all animal containers
class BaseContainer {
public:
    virtual ~BaseContainer() = default;
    virtual void addAnimal(unique_ptr<Animal> animal) = 0;
    virtual void applySubstance(size_t pos) = 0;
    virtual void removeSubstance(size_t pos) = 0;
    virtual void attack(size_t pos1, size_t pos2) = 0;
    virtual void period() = 0; // Simulates time passing
    virtual void talk(size_t pos) const = 0;
    virtual void reorder() = 0; // Sorts animals by age/name
    virtual Animal* getAnimal(size_t pos) = 0;
};

// Template container implementation for type-specific containers
template <typename T>
class ContainerTmpl : public BaseContainer {
protected:
    vector<unique_ptr<Animal>> animals;
    string contType; // Container type identifier
public:
    ContainerTmpl(const string &type) : contType(type) { }
    virtual ~ContainerTmpl() = default;
    virtual void addAnimal(unique_ptr<Animal> animal) override {
        if(!dynamic_cast<T*>(animal.get())) { // Type checking for container safety
            cout << "Invalid animal type for this " << contType << "\n";
            return;
        }
        animals.push_back(move(animal));
        reorder();
    }
    virtual void applySubstance(size_t pos) override {
        if(pos >= animals.size()) return;
        auto newAnimal = animals[pos]->applySubstance();
        if(!newAnimal) return;
        animals.erase(animals.begin() + pos);
        if(dynamic_cast<Monster*>(newAnimal.get())) { // Monster creation kills all animals in container
            for(auto &a : animals)
                cout << a->getName() << " has died of old days" << "\n";
            animals.clear();
            gCR->getFreedom()->addAnimal(move(newAnimal));
        }
        else if(dynamic_cast<BetterMouse*>(newAnimal.get())) {
            if(contType == "Cage")
                gCR->getCageBetterMouse()->addAnimal(move(newAnimal));
            else
                gCR->getAquariumBetterMouse()->addAnimal(move(newAnimal));
        }
        else if(dynamic_cast<BetterBird*>(newAnimal.get())) {
            gCR->getCageBetterBird()->addAnimal(move(newAnimal));
        }
        else if(dynamic_cast<BetterFish*>(newAnimal.get())) {
            gCR->getAquariumBetterFish()->addAnimal(move(newAnimal));
        }
        else {
            addAnimal(move(newAnimal));
        }
        reorder();
    }
    virtual void removeSubstance(size_t pos) override {
        if(pos >= animals.size()) return;
        auto reverted = animals[pos]->removeSubstance();
        if(!reverted) {
            cout << "Invalid substance removal" << "\n";
            return;
        }
        animals.erase(animals.begin() + pos);
        if(dynamic_cast<Mouse*>(reverted.get())) {
            if(contType == "Cage")
                gCR->getCageMouse()->addAnimal(move(reverted));
            else
                gCR->getAquariumMouse()->addAnimal(move(reverted));
        }
        else if(dynamic_cast<Bird*>(reverted.get())) {
            gCR->getCageBird()->addAnimal(move(reverted));
        }
        else if(dynamic_cast<Fish*>(reverted.get())) {
            gCR->getAquariumFish()->addAnimal(move(reverted));
        }
        else {
            addAnimal(move(reverted));
        }
        reorder();
    }
    virtual void attack(size_t pos1, size_t pos2) override { // First animal attacks second, removing it
        if(pos1 >= animals.size() || pos2 >= animals.size()) return;
        animals[pos1]->attack(*animals[pos2]);
        animals.erase(animals.begin() + pos2);
        reorder();
    }
    virtual void period() override { // Advance time and remove dead animals
        vector<size_t> toRemove;
        vector<string> deathNames;
        for(size_t i = 0; i < animals.size(); i++){
            animals[i]->setDaysLived(animals[i]->getDaysLived() + 1);
            if(animals[i]->isDead()){
                toRemove.push_back(i);
                deathNames.push_back(animals[i]->getName());
            }
        }
        for(auto &name : deathNames)
            cout << name << " has died of old days" << "\n";
        for (int i = static_cast<int>(toRemove.size())-1; i >= 0; i--) // Remove in reverse to maintain indices
            animals.erase(animals.begin() + toRemove[i]);
        reorder();
    }
    virtual void talk(size_t pos) const override {
        if(pos >= animals.size()){
            cout << "Animal not found" << "\n";
            return;
        }
        animals[pos]->sayName();
    }
    virtual void reorder() override { // Sort by days lived, then by name
        sort(animals.begin(), animals.end(), [](const unique_ptr<Animal>& a, const unique_ptr<Animal>& b){
            return *a < *b;
        });
    }
    virtual Animal* getAnimal(size_t pos) override {
        if(pos >= animals.size()) return nullptr;
        return animals[pos].get();
    }
};

// Specialized cage containers
template <typename T>
class Cage : public ContainerTmpl<T> {
public:
    Cage() : ContainerTmpl<T>("Cage") { }
};

template <>
class Cage<Fish> { // Specialized to disallow Fish in cages
public:
    Cage() = delete;
};

// Specialized aquarium containers
template <typename T>
class Aquarium : public ContainerTmpl<T> {
public:
    Aquarium() : ContainerTmpl<T>("Aquarium") { }
};

template <>
class Aquarium<Bird> { // Specialized to disallow Birds in aquariums
public:
    Aquarium() = delete;
};

// Freedom container allows any animal type with special rules
template <typename T>
class Freedom : public BaseContainer {
    vector<unique_ptr<Animal>> animals;
public:
    Freedom() { }
    virtual ~Freedom() = default;
    virtual void addAnimal(unique_ptr<Animal> animal) override { // No type checking
        animals.push_back(move(animal));
        reorder();
    }
    virtual void applySubstance(size_t) override {
        cout << "Substance cannot be applied in freedom" << "\n";
    }
    virtual void removeSubstance(size_t) override {
        cout << "Substance cannot be removed in freedom" << "\n";
    }
    virtual void attack(size_t, size_t) override {
        cout << "Animals cannot attack in Freedom" << "\n";
    }
    virtual void period() override { // Same as ContainerTmpl implementation
        vector<size_t> toRemove;
        vector<string> deathNames;
        for(size_t i = 0; i < animals.size(); i++){
            animals[i]->setDaysLived(animals[i]->getDaysLived() + 1);
            if(animals[i]->isDead()){
                toRemove.push_back(i);
                deathNames.push_back(animals[i]->getName());
            }
        }
        for(auto &name : deathNames)
            cout << name << " has died of old days" << "\n";
        for (int i = static_cast<int>(toRemove.size())-1; i >= 0; i--)
            animals.erase(animals.begin() + toRemove[i]);
        reorder();
    }
    virtual void talk(size_t pos) const override {
        if(pos >= animals.size()){
            cout << "Animal not found" << "\n";
            return;
        }
        animals[pos]->sayName();
    }
    virtual void reorder() override {
        sort(animals.begin(), animals.end(), [](const unique_ptr<Animal>& a, const unique_ptr<Animal>& b){
            return *a < *b;
        });
    }
    virtual Animal* getAnimal(size_t pos) override {
        if(pos >= animals.size()) return nullptr;
        return animals[pos].get();
    }
};

// Registry that manages all containers as a singleton
class ContainerRegistry {
    Cage<Bird> cageBird;
    Cage<BetterBird> cageBetterBird;
    Cage<Mouse> cageMouse;
    Cage<BetterMouse> cageBetterMouse;
    Aquarium<Fish> aquariumFish;
    Aquarium<BetterFish> aquariumBetterFish;
    Aquarium<Mouse> aquariumMouse;
    Aquarium<BetterMouse> aquariumBetterMouse;
    Freedom<Animal> freedom;
    vector<BaseContainer*> updateOrder; // Defines order for time periods
    ContainerRegistry() {
        updateOrder = { &cageBird, &cageBetterBird, &cageMouse, &cageBetterMouse,
                        &aquariumFish, &aquariumBetterFish, &aquariumMouse, &aquariumBetterMouse,
                        &freedom };
    }
public:
    static ContainerRegistry& getInstance() { // Singleton pattern
        static ContainerRegistry instance;
        return instance;
    }
    ContainerRegistry(const ContainerRegistry&) = delete; // Prevent copying
    void operator=(const ContainerRegistry&) = delete; // Prevent assignment
    BaseContainer* getCageBird() { return &cageBird; }
    BaseContainer* getCageBetterBird() { return &cageBetterBird; }
    BaseContainer* getCageMouse() { return &cageMouse; }
    BaseContainer* getCageBetterMouse() { return &cageBetterMouse; }
    BaseContainer* getAquariumFish() { return &aquariumFish; }
    BaseContainer* getAquariumBetterFish() { return &aquariumBetterFish; }
    BaseContainer* getAquariumMouse() { return &aquariumMouse; }
    BaseContainer* getAquariumBetterMouse() { return &aquariumBetterMouse; }
    BaseContainer* getFreedom() { return &freedom; }
    const vector<BaseContainer*>& getUpdateOrder() const { return updateOrder; }
};

// Factory function to create animals of specific types
unique_ptr<Animal> createAnimal(const string &type, const string &name, int days) {
    if(type == "M") return make_unique<Mouse>(name, days);
    if(type == "BM") return make_unique<BetterMouse>(name, days);
    if(type == "F") return make_unique<Fish>(name, days);
    if(type == "BF") return make_unique<BetterFish>(name, days);
    if(type == "B") return make_unique<Bird>(name, days);
    if(type == "BB") return make_unique<BetterBird>(name, days);
    return nullptr;
}

int main(){
    ios::sync_with_stdio(false); // Optimization for I/O
    cin.tie(nullptr);

    int C;
    cin >> C; // Number of commands
    string dummy;
    getline(cin, dummy); // Clear the input buffer

    gCR = &ContainerRegistry::getInstance(); // Initialize singleton

    // Map container names to their respective instances
    map<string, BaseContainer*> reg;
    reg["CageB"] = gCR->getCageBird();
    reg["CageBB"] = gCR->getCageBetterBird();
    reg["CageM"] = gCR->getCageMouse();
    reg["CageBM"] = gCR->getCageBetterMouse();
    reg["AquariumF"] = gCR->getAquariumFish();
    reg["AquariumBF"] = gCR->getAquariumBetterFish();
    reg["AquariumM"] = gCR->getAquariumMouse();
    reg["AquariumBM"] = gCR->getAquariumBetterMouse();
    reg["Freedom"] = gCR->getFreedom();

    // Process commands
    for(int i = 0; i < C; i++){
        string line;
        getline(cin, line);
        if(line.empty()){ // Skip empty lines
            i--;
            continue;
        }
        istringstream iss(line);
        string command;
        iss >> command;
        if(command == "CREATE"){ // Create and place a new animal
            string type, name, inToken, container;
            int days;
            iss >> type >> name >> inToken >> container >> days;
            unique_ptr<Animal> animal = createAnimal(type, name, days);
            if(!animal) continue;
            animal->sayName();
            string key = (container == "Freedom") ? "Freedom" : container + type;
            if(reg.find(key) != reg.end()){
                reg[key]->addAnimal(move(animal));
            }
        }
        else if(command == "APPLY_SUBSTANCE"){ // Transform an animal
            string container, type;
            size_t pos;
            iss >> container;
            if(container == "Freedom"){
                cout << "Substance cannot be applied in freedom" << "\n";
            } else {
                iss >> type >> pos;
                string key = container + type;
                if(reg.find(key) != reg.end()){
                    reg[key]->applySubstance(pos);
                }
            }
        }
        else if(command == "REMOVE_SUBSTANCE"){ // Reverse transformation
            string container, type;
            size_t pos;
            iss >> container;
            if(container == "Freedom"){
                cout << "Substance cannot be removed in freedom" << "\n";
            } else {
                iss >> type >> pos;
                string key = container + type;
                if(reg.find(key) != reg.end()){
                    reg[key]->removeSubstance(pos);
                }
            }
        }
        else if(command == "ATTACK"){ // One animal attacks another
            string container, type;
            size_t pos1, pos2;
            iss >> container;
            if(container == "Freedom"){
                cout << "Animals cannot attack in Freedom" << "\n";
            } else {
                iss >> type >> pos1 >> pos2;
                string key = container + type;
                if(reg.find(key) != reg.end()){
                    reg[key]->attack(pos1, pos2);
                }
            }
        }
        else if(command == "TALK"){ // Make an animal speak
            string container, type;
            size_t pos;
            iss >> container;
            if(container == "Freedom"){
                iss >> pos;
                reg["Freedom"]->talk(pos);
            } else {
                iss >> type >> pos;
                string key = container + type;
                if(reg.find(key) != reg.end()){
                    reg[key]->talk(pos);
                }
            }
        }
        else if(command == "PERIOD"){ // Advance time in all containers
            for(auto containerPtr : gCR->getUpdateOrder()){
                containerPtr->period();
            }
        }
    }

    return 0;
}