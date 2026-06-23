#include "eniesLobby.h"

/*
 * BattleContext
 */
BattleContext::BattleContext() {
    turnCount = 0;
    morale = 0;
    alarmLevel = 0;
    rescueProgress = 0;
    escapeProgress = 0;
    busterCallTimer = 0;
    mainGateDestroyed = false;
    robinRescued = false;
    bridgeOpened = false;
    battleEnded = false;
    resultCode = "";
}

void BattleContext::nextTurn() {
    turnCount++;
}

/*
 * Character
 */
Character::Character() {
    name = "";
    hp = 0;
    maxHp = 0;
    atk = 0;
    def = 0;
    speed = 0;
    energy = 0;
    alive = false;
    defeatedEnemythisturn = false;
}

Character::Character(string name, int hp, int atk, int def, int speed, int energy) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->alive = (hp > 0);
}

Character::~Character() {
    // TODO_03
}

int Character::attack(Building* target, BattleContext& context) {
    return 0;
}

int Character::specialSkill(Building* target, BattleContext& context) {
    return 0;
}

void Character::endTurn(BattleContext& context) {
    return ;
}

void Character::receiveDamage(int damage) {
    int actual_damage = damage - def;
    if(actual_damage > 0){
        hp = hp - actual_damage;
        if(hp <= 0) {this->hp = 0; this->alive = false;}
    }
}

bool Character::isAlive() const {
    return alive;
}

string Character::getName() const {
    return name;
}

int Character::getHP() const {
    return hp;
}

int Character::getSpeed() const {
    return speed;
}

int Character::getMaxHP() const {
    return maxHp;
}

int Character::getDef() const {
    return def;
}

int Character::getEnergy() const {
    return energy;
}

int Character::getAtk() const {
    return atk;
}

int Character::getusedSkill() const{
    return usedSkill;
}

void Character::setusedSkill(bool fix){
    usedSkill = fix;
}

void Character::setDef(int def){
    if(def < 0) this->def = 0;
    else this->def = def;
}

void Character::setSpeed(int speed){
    if(speed < 0) this->speed = 0;
    else this->speed = speed;
}

void Character::setHP(int hp){
    if(hp < 0) this->hp = 0;
    else this->hp = hp;
}

bool Character::isStrawHat() const {
    return false;
}

bool Character::isCP9() const {
    return false;
}

/*
 * StrawHat
 */
StrawHat::StrawHat() : Character() {
    bounty = 0;
}

StrawHat::StrawHat(string name, int hp, int atk, int def, int speed, int energy, long long bounty) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->bounty = bounty;
    this->alive = (hp > 0);
}

bool StrawHat::isStrawHat() const {
    // TODO_13
    return true;
}

string StrawHat::str() const {
    return "StrawHat[name=" + name +
       ", hp=" + to_string(hp) +
       ", atk=" + to_string(atk) +
       ", def=" + to_string(def) +
       ", speed=" + to_string(speed) +
       ", energy=" + to_string(energy) +
       ", bounty=" + to_string(bounty) +
       "]";
}

/*
 * Luffy
 */
Luffy::Luffy(string name, int hp, int atk, int def, int speed, int energy, long long bounty) { 
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->bounty = bounty;
    this->alive = (hp > 0);
}

int Luffy::attack(Character* target, BattleContext& context) {
    int damage = atk;

    double hpPercent = (double) hp / maxHp;

    if (hpPercent <= 0.3) {
        damage = ceil(atk * 1.3 - 1e-9);
    }
    else if (hpPercent <= 0.5) {
        damage = ceil(atk * 1.15 - 1e-9);
    }

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    if (!target->isAlive()) {
        defeatedEnemythisturn = true;
        context.morale += 5;
        context.clampStats();
    }

    return actualDamage;
}

int Luffy::specialSkill(Character* target, BattleContext& context) {
    int damage = 0;

    double hpPercent = (double) hp / maxHp;

    if (energy >= 20 && hpPercent >= 0.15) {
        energy -= 20;
        usedSkill = true;

        damage = 2 * atk;

        speed += 15;
        atk += 15;

        context.alarmLevel += 10;
        context.clampStats();

        hp -= ceil(0.08 * maxHp - 1e-9);

        if (hp <= 0) {
            hp = 0;
            alive = false;
        }
    }

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    if (!target->isAlive()) {
        defeatedEnemythisturn = true;
    }

    return actualDamage;
}

int Luffy::attack(Building* target, BattleContext& context) {
    int damage = atk;

    double hpPercent = (double) hp / maxHp;

    if (hpPercent <= 0.3) {
        damage = ceil(atk * 1.3 - 1e-9);
    }
    else if (hpPercent <= 0.5) {
        damage = ceil(atk * 1.15 - 1e-9);
    }

    target->receiveDamage(damage);

    if(target->isDestroyed()) target->onDestroyed(context);

    return damage;
}

int Luffy::specialSkill(Building* target, BattleContext& context) {
    int damage = 0;
    
    double hpPercent = (double) hp / maxHp;

    if (energy >= 20 && hpPercent >= 0.15) {
        energy -= 20;
        usedSkill = true;

        damage = 2 * atk;

        speed += 15;
        atk += 15;

        target->receiveDamage(damage);
        if(target->isDestroyed()) target->onDestroyed(context);

        context.alarmLevel += 10;
        context.clampStats();

        hp -= ceil(0.08 * maxHp - 1e-9);

        if (hp <= 0) {
            hp = 0;
            alive = false;
        }
    }
    return damage;
}

void Luffy::endTurn(BattleContext& context) {
    if ((double)hp / maxHp <= 0.3) {
        context.morale += 3;
        context.clampStats();
    }

    if (defeatedEnemythisturn) {
        energy += 5;
        clampStats();
    }

    defeatedEnemythisturn = false;
}

/*
 * Zoro
 */
Zoro::Zoro(string name, int hp, int atk, int def, int speed, int energy, long long bounty) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->bounty = bounty;
    this->alive = (hp > 0);
}

int Zoro::attack(Character* target, BattleContext& context) {
    int damage = atk + ceil(def * 0.2- 1e-9);

    if (target->getHP() < (double)(target->getMaxHP() * 0.4)) {
        damage = ceil(damage * 1.15 - 1e-9) ;
    }

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    if (!target->isAlive()) {
        defeatedEnemythisturn = true;
    }

    return actualDamage;
}

int Zoro::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 15) {
        energy -= 15;
        usedSkill = true;

        int damage = ceil(atk * 2.2 - 1e-9);

        if (target->getHP() < (double)(target->getMaxHP() * 0.5)) {
            damage = ceil(damage * 1.5 - 1e-9);
        }

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;

            energy += 8;
            clampStats();
            context.morale += 4;
            context.clampStats();
        }
    }

    return actualDamage;
}

int Zoro::attack(Building* target, BattleContext& context) {
    int damage = atk + ceil(def * 0.2 - 1e-9);

    target->receiveDamage(damage);
    
    if(target->isDestroyed()) target->onDestroyed(context);

    return damage;
}

int Zoro::specialSkill(Building* target, BattleContext& context) {
    int damage = 0;

    if (energy >= 15) {
        energy -= 15;
        usedSkill = true;

        damage = ceil(atk * 2.2- 1e-9);

        target->receiveDamage(damage);
        if(target->isDestroyed()) target->onDestroyed(context);
    }

    return damage;
}

void Zoro::endTurn(BattleContext& context) {
    if (defeatedEnemythisturn) {
        context.morale += 6;
        context.clampStats();
        atk = ceil(atk * 1.05 - 1e-9);
    }

    defeatedEnemythisturn = false;
}

/*
 * Sanji
 */
Sanji::Sanji(string name, int hp, int atk, int def, int speed, int energy, long long bounty) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->bounty = bounty;
    this->alive = (hp > 0);
}

int Sanji::attack(Character* target, BattleContext& context) {
    int damage = atk + ceil(speed * 0.5 - 1e-9);

    if (target->getDef() < def) {
        damage = ceil(damage * 1.1 - 1e-9);
    }

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    if (!target->isAlive()) {
        defeatedEnemythisturn = true;
    }

    return actualDamage;
}

int Sanji::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 18) {
        energy -= 18;
        usedSkill = true;

        int damage = ceil(atk * 2.1 - 1e-9);

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        if (dynamic_cast<Jabra*>(target)) {
            target->setDef(target->getDef() - 12);
        }
        else {
            target->setDef(target->getDef() - 8);
        }

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
        }
    }

    return actualDamage;
}

int Sanji::attack(Building* target, BattleContext& context) {
    int damage = atk + ceil(speed * 0.5 - 1e-9);

    target->receiveDamage(damage);
    if(target->isDestroyed()) target->onDestroyed(context);

    return damage;
}

int Sanji::specialSkill(Building* target, BattleContext& context) {
    int damage = 0;

    if (energy >= 18) {
        energy -= 18;
        usedSkill = true;

        damage = ceil(atk * 2.1 - 1e-9);

        target->receiveDamage(damage);
        if(target->isDestroyed()) target->onDestroyed(context);
    }

    return damage;
}

void Sanji::endTurn(BattleContext& context) {
    if (defeatedEnemythisturn) {
        context.morale += 8;
        context.clampStats();
        atk = ceil(atk * 1.1 - 1e-9);
    }

    defeatedEnemythisturn = false;
}

/*
 * Nami
 */
Nami::Nami(string name, int hp, int atk, int def, int speed, int energy, long long bounty) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->bounty = bounty;
    this->alive = (hp > 0);
}

int Nami::attack(Character* target, BattleContext& context) {
    //int ignoredDef = ceil(target->getDef() * 0.3); rồi ceil khúc nào mới đc =))

    int actualDef = ceil(target->getDef() - (target->getDef() * 0.3));
    int ignoreddef = target->getDef() - actualDef;
    int actualDamage = max(0, atk - actualDef);

    target->receiveDamage(atk + ignoreddef);

    if (!target->isAlive()) {
        defeatedEnemythisturn = true;
        context.morale += 5;
        context.clampStats();
    }

    return actualDamage;
}

int Nami::attack(Building* target, BattleContext& context) {
    int damage = ceil(atk * 0.5 - 1e-9);

    target->receiveDamage(damage);
    if(target->isDestroyed()) target->onDestroyed(context);
    return damage;
}

int Nami::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 20) {
        energy -= 20;
        usedSkill = true;

        int damage = atk + 40;

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        target->setSpeed(target->getSpeed() - 10);

        context.busterCallTimer += 1;
        context.alarmLevel -= 5;
        context.clampStats();

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale += 5;
            context.clampStats();
        }
    }

    return actualDamage;
}

int Nami::specialSkill(Building* target, BattleContext& context) {
    int damage = 0;

    if (energy >= 20) {
        energy -= 20;
        usedSkill = true;

        damage = ceil((atk + 40) * 1.5 - 1e-9);

        target->receiveDamage(damage);
        if(target->isDestroyed()) target->onDestroyed(context);

        context.busterCallTimer += 1;
        context.alarmLevel -= 5;
        context.clampStats();
    }

    return damage;
}

void Nami::endTurn(BattleContext& context) {
    if (defeatedEnemythisturn) {
        energy += 6;
        clampStats();
    }

    defeatedEnemythisturn = false;
}

/*
 * Chopper
 */
Chopper::Chopper(string name, int hp, int atk, int def, int speed, int energy, long long bounty) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->bounty = bounty;
    this->alive = (hp > 0);
}

int Chopper::attack(Character* target, BattleContext& context) {
    int damage = atk;

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    return actualDamage;
}

int Chopper::specialSkill(Character* target, BattleContext& context) {
    if (target == nullptr) return 0;

    //if (target->getHP() == target->getMaxHP()) return 0;

    if (energy >= 15){
        energy -= 15;
        usedSkill = true;

        int heal = 35 + ceil(atk * 0.5 - 1e-9);

        target->setHP(target->getHP() + heal);

        if (target->getHP() > target->getMaxHP()) {
            target->setHP(target->getMaxHP());
        }

        if (dynamic_cast<Luffy*>(target) != nullptr) {
            context.morale += 5;
            context.clampStats();
        }
    }

    return 0;
}

int Chopper::attack(Building* target, BattleContext& context) {
    int damage = atk;
    target->receiveDamage(damage);
    if(target->isDestroyed()) target->onDestroyed(context);
    return damage;
}

int Chopper::specialSkill(Building* target, BattleContext& context) {
    return 0;
}

void Chopper::endTurn(BattleContext& context) {
}

/*
 * Usopp
 */
Usopp::Usopp(string name, int hp, int atk, int def, int speed, int energy, long long bounty) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->bounty = bounty;
    this->alive = (hp > 0);
}

int Usopp::attack(Character* target, BattleContext& context) {
    int damage = atk;

    if (target->getSpeed() < 50) {
        damage = ceil(damage * 1.2 - 1e-9);
    }

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    return actualDamage;
}

int Usopp::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 16) {
        energy -= 16;
        usedSkill = true;

        int damage = ceil(atk * 0.8 - 1e-9);

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        target->setSpeed(target->getSpeed() - 12);

        context.escapeProgress += 8;
        context.clampStats();
    }

    return actualDamage;
}

int Usopp::attack(Building* target, BattleContext& context) {
    int damage = ceil(atk * 0.5 - 1e-9);

    target->receiveDamage(damage);
    if(target->isDestroyed()) target->onDestroyed(context);

    return damage;
}

int Usopp::specialSkill(Building* target, BattleContext& context) {
    int damage = 0;

    if (energy >= 16) {
        energy -= 16;
        usedSkill = true;

        damage = ceil(atk * 0.8 - 1e-9);

        target->receiveDamage(damage);
        if(target->isDestroyed()) target->onDestroyed(context);

        context.escapeProgress += 8;
        context.clampStats();
    }

    return damage;
}

void Usopp::endTurn(BattleContext& context) {
    context.morale += 10;
    context.clampStats();
}

/*
 * Franky
 */
Franky::Franky(string name,int hp, int atk, int def, int speed, int energy, long long bounty) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->bounty = bounty;
    this->alive = (hp > 0);
}

int Franky::attack(Character* target, BattleContext& context) {
    int damage = atk + ceil(def * 0.3 - 1e-9);

    damage = ceil(damage * 1.1 - 1e-9);

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    if (!target->isAlive()) {
        defeatedEnemythisturn = true;
        context.morale += 5;
        context.clampStats();
    }

    return actualDamage;
}

int Franky::attack(Building* target, BattleContext& context) {
    int damage = atk + ceil(def * 0.3 - 1e-9);

    target->receiveDamage(damage);
    if(target->isDestroyed()) target->onDestroyed(context);

    return damage;
}

int Franky::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    // Coup de Vent
    if (energy >= 30) {
        energy -= 30;
        usedSkill = true;

        int damage = ceil(atk * 1.2 - 1e-9);

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale += 5;
            context.clampStats();
        }
    }

    // Strong Right
    else if (energy >= 20) {
        energy -= 20;
        usedSkill = true;
        int damage = ceil(atk * 1.8 - 1e-9);

        if (dynamic_cast<Lucci*>(target)) {
            damage = ceil(damage * 1.2 - 1e-9);
        }

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        target->setSpeed(target->getSpeed() - 8);

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale += 5;
            context.clampStats();
        }
    }

    return actualDamage;
}

int Franky::specialSkill(Building* target, BattleContext& context) {
    int damage = 0;

    // Coup de Vent
    if (energy >= 30) {
        energy -= 30;
        usedSkill = true;

        damage = target->getHP();

        target->setHP(0);
        if(target->isDestroyed()) target->onDestroyed(context);
    }

    // Strong Right
    else if (energy >= 20) {
        energy -= 20;
        usedSkill = true;
        damage = ceil(atk * 1.8);

        target->receiveDamage(damage);
        if(target->isDestroyed()) target->onDestroyed(context);
    }

    return damage;
}

void Franky::endTurn(BattleContext& context) {
    double hpPercent = (double) hp / maxHp;

    if (hpPercent > 0.7) {
        def += 5;
    }

    if (hpPercent < 0.3) {
        atk = ceil(atk * 1.1);
    }

    defeatedEnemythisturn = false;
}

/*
 * CP9Agent
 */
CP9Agent::CP9Agent() : Character() {
    doriki = 0;
}

CP9Agent::CP9Agent(string name, int hp, int atk, int def, int speed, int energy, long long doriki) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->doriki = doriki;
    this->alive = (hp > 0);
}

bool CP9Agent::isCP9() const {
    return true;
}

string CP9Agent::str() const {
    string str = "";

    str += "CP9[name=" + name +
       ", hp=" + to_string(hp) +
       ", atk=" + to_string(atk) +
       ", def=" + to_string(def) +
       ", speed=" + to_string(speed) +
       ", energy=" + to_string(energy) +
       ", doriki=" + to_string(doriki) +
       "]";
    
    return str;
}

/*
 * Lucci
 */
Lucci::Lucci(string name, int hp, int atk, int def, int speed, int energy, long long doriki) {
    maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->doriki = doriki;
    alive = (hp > 0);
}

int Lucci::attack(Character* target, BattleContext& context) {
    int damage = atk + ceil(doriki / 20.0);

    if (target->getHP() < (double)(target->getMaxHP() * 0.5)) {
        damage = ceil(damage * 1.2 - 1e-9);
    }

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    return actualDamage;
}

int Lucci::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 25) {
        energy -= 25;
        usedSkill = true;

        int damage = ceil(atk * 2.8 - 1e-9);

        // ignore 50% defense
        int minusDef = target->getDef() - ceil(target->getDef() * 0.5- 1e-9);
        int currentDef = ceil(target->getDef() * 0.5- 1e-9);

        actualDamage = max(0,damage - currentDef);

        target->receiveDamage(damage + minusDef);

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale -= 10;
            context.clampStats();
        }
    }

    return actualDamage;
}

void Lucci::endTurn(BattleContext& context) {
    double hpPercent = (double) hp / maxHp;

    if (hpPercent < 0.4) {
        atk = ceil(atk * 1.05 - 1e-9);
    }

    defeatedEnemythisturn = false;
}

/*
 * Kaku
 */
Kaku::Kaku(string name, int hp, int atk, int def, int speed, int energy, long long doriki) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->doriki = doriki;
    this->alive = (hp > 0);
}

int Kaku::attack(Character* target, BattleContext& context) {
    int actualDamage = max(0, atk - target->getDef());

    target->receiveDamage(atk);

    if (!target->isAlive()) {
        context.morale -= 5;
        context.clampStats();
    }

    return actualDamage;
}

int Kaku::specialSkill(Character* target, BattleContext& context) {
    int totalDamage = 0;

    if (energy >= 20) {
        energy -= 20;
        usedSkill = true;

        // hit 1
        int hit1 = ceil(atk * 1.2 - 1e-9);
        target->receiveDamage(hit1);

        int actual1 = max(0, hit1 - target->getDef());

        totalDamage += actual1;

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale -= 5;
            context.clampStats();
            return totalDamage;
        }

        // hit 2
        int hit2 = atk;

        target->receiveDamage(hit2);

        int actual2 = max(0, hit2 - target->getDef());

        totalDamage += actual2;

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale -= 5;
            context.clampStats();
            return totalDamage;
        }

        // hit 3
        int hit3 = ceil(atk * 0.8 - 1e-9);

        target->receiveDamage(hit3);

        int actual3 = max(0, hit3 - target->getDef());

        totalDamage += actual3;

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale -= 5;
            context.clampStats();
        }
    }

    return totalDamage;
}

void Kaku::endTurn(BattleContext& context) {
    defeatedEnemythisturn = false;
}

/*
 * Jabra
 */
Jabra::Jabra(string name,int hp, int atk, int def, int speed, int energy, long long doriki) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->doriki = doriki;
    this->alive = (hp > 0);
}

int Jabra::attack(Character* target, BattleContext& context) {
    int damage = atk;

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    return actualDamage;
}

int Jabra::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 18) {
        energy -= 18;
        usedSkill = true;

        int damage = ceil(atk * 1.5 - 1e-9);

        double hpPercent = (double) hp / maxHp;

        if (hpPercent < 0.3) {
            damage = ceil(damage * 1.25 - 1e-9);
        }

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale -= 5;
            context.clampStats();
        }
    }

    return actualDamage;
}

void Jabra::endTurn(BattleContext& context) {
    defeatedEnemythisturn = false;
}

/*
 * Blueno
 */
Blueno::Blueno(string name, int hp, int atk, int def, int speed, int energy, long long doriki) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->doriki = doriki;
    this->alive = (hp > 0);
}

int Blueno::attack(Character* target, BattleContext& context) {
    int damage = atk;

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    if (!target->isAlive()) {
        context.morale -= 5;
        context.clampStats();
    }

    return actualDamage;
}

int Blueno::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 15) {
        energy -= 15;
        usedSkill = true;

        int damage = ceil(atk * 1.3 - 1e-9);

        double hpPercent = (double) hp / maxHp;

        if (hpPercent > 0.5) {
            damage += 20;
        }
        else {
            damage += 40;
        }

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale -= 5;
            context.clampStats();
        }
    }

    return actualDamage;
}

void Blueno::endTurn(BattleContext& context) {
    defeatedEnemythisturn = false;
}

/*
 * Kalifa
 */
Kalifa::Kalifa(string name, int hp, int atk, int def, int speed, int energy, long long doriki) {
    maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->doriki = doriki;
    alive = (hp > 0);
}

int Kalifa::attack(Character* target, BattleContext& context) {
    int damage = atk;

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    return actualDamage;
}

int Kalifa::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 18) {
        energy -= 18;
        usedSkill = true;

        int damage = ceil(atk * 1.4 - 1e-9);

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        target->setSpeed(target->getSpeed() - 6);

        if (dynamic_cast<Nami*>(target)){
            context.morale -= 12;
            context.clampStats();
        }
        else {
            context.morale -= 8;
            context.clampStats();
        }

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
        }
    }

    return actualDamage;
}

void Kalifa::endTurn(BattleContext& context) {
    defeatedEnemythisturn = false;
}

/*
 * Kumadori
 */
Kumadori::Kumadori(string name, int hp, int atk, int def, int speed, int energy, long long doriki) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->doriki = doriki;
    this->alive = (hp > 0);
}

int Kumadori::attack(Character* target, BattleContext& context) {
    int damage = atk;

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    if (!target->isAlive()) {
        context.morale -= 5;
        context.clampStats();
    }

    return actualDamage;
}

int Kumadori::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 16) {
        energy -= 16;
        usedSkill = true;

        int damage = 30 + ceil(doriki / 10.0);

        double hpPercent = (double) hp / maxHp;

        if (hpPercent < 0.4) {
            damage += 25;
        }

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale -= 5;
            context.clampStats();
        }
    }

    return actualDamage;
}

void Kumadori::endTurn(BattleContext& context) {
    defeatedEnemythisturn = false;
}

/*
 * Fukurou
 */
Fukurou::Fukurou(string name,int hp, int atk, int def, int speed, int energy, long long doriki) {
    this->maxHp = hp;
    this->name = name;
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->doriki = doriki;
    this->alive = (hp > 0);
}

int Fukurou::attack(Character* target, BattleContext& context) {
    int damage = atk;

    int actualDamage = max(0, damage - target->getDef());

    target->receiveDamage(damage);

    return actualDamage;
}

int Fukurou::specialSkill(Character* target, BattleContext& context) {
    int actualDamage = 0;

    if (energy >= 14) {
        energy -= 14;
        usedSkill = true;

        int damage = ceil(atk * 1.3 - 1e-9);

        if (context.StrawHat_lowestHP == target) {
            damage += 20;
        }

        actualDamage = max(0, damage - target->getDef());

        target->receiveDamage(damage);

        if (!target->isAlive()) {
            defeatedEnemythisturn = true;
            context.morale -= 6;
            context.clampStats();
        }
    }

    return actualDamage;
}

void Fukurou::endTurn(BattleContext& context) {
    defeatedEnemythisturn = false;
}

/*
 * Building
 */
Building::Building(string name, int hp) {
    this->maxHP = hp;
    this->hp = hp;
    this->name = name;
    destroyed = (hp <= 0);
}

Building::~Building() {
    // TODO_66
}

void Building::receiveDamage(int damage) {
    hp = hp - damage;
    if(hp <= 0) {hp = 0; destroyed = true;}
}

bool Building::isDestroyed() const {
    return destroyed;
}

void Building::onDestroyed(BattleContext& context) {
    return ;
}

string Building::str() const {
    return "Building[name=" + name +
        ", hp=" + to_string(hp) +
        ", maxHP=" + to_string(maxHP) +
        ", destroyed=" +
        string(destroyed ? "true" : "false") +
        "]";
}

string Building::getName() const {
    return name;
}

int Building::getMaxHP() const {
    return maxHP;
}

int Building::getHP() const {
    return hp;
}

void Building::setHP(int hp) {
    this->hp = hp;

    if (this->hp <= 0) {
        this->hp = 0;
        destroyed = true;
    }
}

/*
 * MainGate
 */
MainGate::MainGate(string name, int hp) : Building(name, hp) {}

void MainGate::applyEffect(BattleContext& context) {
    // TODO: implement
}

void MainGate::onDestroyed(BattleContext& context) {
    context.mainGateDestroyed = true;
    context.rescueProgress += 20;
    context.morale += 5;
    context.clampStats();
}

/*
 * Courthouse
 */
Courthouse::Courthouse(string name, int hp) : Building(name,hp) {}

void Courthouse::applyEffect(BattleContext& context) {
    if(!this->destroyed) {
    context.alarmLevel += 5;
    context.clampStats();
    }
}

void Courthouse::onDestroyed(BattleContext& context) {
    context.alarmLevel -= 20;
    context.clampStats();
}

/*
 * TowerOfJustice
 */
TowerOfJustice::TowerOfJustice(string name, int hp) : Building(name, hp) {}

void TowerOfJustice::applyEffect(BattleContext& context) {
    if(context.mainGateDestroyed && !context.robinRescued){
        context.rescueProgress += 5;
        context.clampStats();
        if(context.rescueProgress >= 100 ){
            context.robinRescued = true;
            context.morale += 10;
            context.clampStats();
        }
    }   
}

/*
 * BridgeOfHesitation
 */
BridgeOfHesitation::BridgeOfHesitation(string name,int hp) : Building(name, hp) {}

void BridgeOfHesitation::applyEffect(BattleContext& context) {
    if(context.robinRescued){
        context.bridgeOpened = true;
        context.escapeProgress += 5;
        context.clampStats();
        if (context.escapeProgress >= 100) {
            context.battleEnded = true;
            if(context.resultCode == "" || context.resultCode == "BUSTER_CALL") context.resultCode = "STRAW_HAT_WIN";
        }
    }
}

/*
 * BusterCallShip
 */
BusterCallShip::BusterCallShip(string name, int hp) : Building(name,hp) {}

void BusterCallShip::applyEffect(BattleContext& context) {
    if(!this->destroyed) {
        context.busterCallTimer--;
        context.clampStats();
        if (context.busterCallTimer <= 0) {
            context.battleEnded = true;
            if(context.resultCode == "") context.resultCode = "BUSTER_CALL";
        }
    }
}

void BusterCallShip::onDestroyed(BattleContext& context) {
    if(this->destroyed){
        context.busterCallTimer += 3;
        context.clampStats();
    }
}

/*
 * EniesLobbyBattle
 */
EniesLobbyBattle::EniesLobbyBattle(const string& filename) {
    strawHatCount = 0;
    cp9Count = 0;
    buildingCount = 0;

    strawHats = new Character*[7];
    cp9Agents = new Character*[7];
    buildings = new Building*[5];
    
    mainGate = nullptr;
    courthouse = nullptr;
    bridge = nullptr;
    busterCallShip = nullptr;

    loadFromFile(filename);
}

EniesLobbyBattle::~EniesLobbyBattle() {

    // ===== STRAW HATS =====
    for(int i = 0; i < strawHatCount; i++) {
        delete strawHats[i];
        strawHats[i] = nullptr;
    }

    delete[] strawHats;
    strawHats = nullptr;

    // ===== CP9 =====
    for(int i = 0; i < cp9Count; i++) {
        delete cp9Agents[i];
        cp9Agents[i] = nullptr;
    }

    delete[] cp9Agents;
    cp9Agents = nullptr;

    // ===== BUILDINGS =====
    for(int i = 0; i < buildingCount; i++) {
        delete buildings[i];
        buildings[i] = nullptr;
    }

    delete[] buildings;
    buildings = nullptr;

    // ===== TURN ORDER LINKED LIST =====
    TurnNode* current = turnOrder;

    while(current != nullptr) {

        TurnNode* temp = current;

        current = current->next;

        delete temp;
    }

    turnOrder = nullptr;
}

void EniesLobbyBattle::loadFromFile(const string& filename) {
    turnOrder = nullptr;
    maxTurns = 0;

    ifstream fin(filename);
    
    if (!fin.is_open()){
        return;}

    else {
        string line;

        while(getline(fin,line)){
            stringstream ss(line);
            string type;
            ss >> type;

            if(type == "CONTEXT") {

                ss >> context.morale
                >> context.alarmLevel
                >> context.rescueProgress
                >> context.escapeProgress
                >> context.busterCallTimer
                >> maxTurns;
            }

            else if(type == "STRAW_HAT"){
                string name;
                int hp, atk, def, speed, energy;
                long long bounty;

                ss >> name >> hp >> atk >> def >> speed >> energy >> bounty;

                if(name == "Luffy") addStrawHat(new Luffy(name,hp,atk,def,speed,energy,bounty));

                else if(name == "Zoro") addStrawHat(new Zoro(name,hp, atk, def, speed, energy, bounty));

                else if(name == "Sanji") addStrawHat(new Sanji(name,hp, atk, def, speed, energy, bounty));

                else if(name == "Nami") addStrawHat(new Nami(name, hp, atk, def, speed, energy, bounty));

                else if(name == "Chopper") addStrawHat(new Chopper(name,  hp, atk, def, speed, energy, bounty));

                else if(name == "Usopp") addStrawHat(new Usopp(name,  hp, atk, def, speed, energy, bounty));

                else if(name == "Franky") addStrawHat(new Franky(name, hp, atk, def, speed, energy, bounty));
            }

            else if(type == "CP9"){
                string name;
                int hp, atk, def, speed, energy;
                long long doriki;

                ss >> name >> hp >> atk >> def >> speed >> energy >> doriki;

                if(name == "Lucci") addCP9Agent(new Lucci(name, hp, atk, def, speed, energy, doriki));

                else if(name == "Kaku") addCP9Agent(new Kaku(name, hp, atk, def, speed, energy, doriki));

                else if(name == "Jabra") addCP9Agent(new Jabra(name, hp, atk, def, speed, energy, doriki));

                else if(name == "Blueno") addCP9Agent(new Blueno(name, hp, atk, def, speed, energy, doriki));

                else if(name == "Kalifa") addCP9Agent(new Kalifa(name, hp, atk, def, speed, energy, doriki));

                else if(name == "Kumadori") addCP9Agent(new Kumadori(name,hp, atk, def, speed, energy, doriki));

                else if(name == "Fukurou") addCP9Agent(new Fukurou(name, hp, atk, def, speed, energy, doriki));
            }

            else if(type == "BUILDING"){
                string name;
                int hp;

                ss >> name >> hp;
                
                if(name == "MainGate") addBuilding(new MainGate(name,hp));

                else if(name == "Courthouse") addBuilding(new Courthouse(name, hp));

                else if(name == "TowerOfJustice") addBuilding(new TowerOfJustice(name, hp));

                else if(name == "BridgeOfHesitation") addBuilding(new BridgeOfHesitation(name, hp));

                else if(name == "BusterCallShip") addBuilding(new BusterCallShip(name, hp));
            }
        }
    }

    fin.close();

    buildTurnOrder();
}

void EniesLobbyBattle::addStrawHat(Character* character) {
    strawHats[strawHatCount] = character;
    strawHatCount++;
}

void EniesLobbyBattle::addCP9Agent(Character* character) {
    cp9Agents[cp9Count] = character;
    cp9Count++;
}

void EniesLobbyBattle::addBuilding(Building* building) {
    buildings[buildingCount] = building;

    if (dynamic_cast<MainGate*>(buildings[buildingCount]))
    mainGate = buildings[buildingCount];

    else if (dynamic_cast<Courthouse*>(buildings[buildingCount]))
        courthouse = buildings[buildingCount];

    else if (dynamic_cast<BusterCallShip*>(buildings[buildingCount]))
        busterCallShip = buildings[buildingCount];

    else if (dynamic_cast<BridgeOfHesitation*>(buildings[buildingCount]))
        bridge = buildings[buildingCount];

    buildingCount++;
}

void EniesLobbyBattle::buildTurnOrder() {
    TurnNode* tail = nullptr;

    for(int i = 0; i < strawHatCount; i++){
        TurnNode* node = new TurnNode(strawHats[i]);
        
        if(turnOrder == nullptr){
            turnOrder = node;
            tail = node;}

        else{
            tail->next = node;
            tail = tail->next;}
    }

    for(int i = 0; i < cp9Count; i++){
        TurnNode* node1 = new TurnNode(cp9Agents[i]);

        if(turnOrder == nullptr){
        turnOrder = tail = node1;}

        else{
            tail->next = node1;
            tail = node1;}
    }
}

void EniesLobbyBattle::runBattle() {
    if (maxTurns == 0) {context.resultCode = "TIME_OUT";}
    
    if (cp9Count == 0){
        context.battleEnded = true;
        context.resultCode = "STRAW_HAT_WIN_BY_DEFEAT_CP9";
    }
    
    if (strawHatCount == 0){
        context.battleEnded = true;
        context.resultCode = "CP9_WIN";
    }

    if (context.busterCallTimer <= 0) {
        context.battleEnded = true;
        context.resultCode = "BUSTER_CALL";
    }

    while (!context.battleEnded && context.turnCount < maxTurns) {

        if (turnOrder == nullptr) {
            break;
        }

        Character* current = turnOrder->character_data;

        // process current turn
        if (current->isAlive()) {
            processTurn(current);
        }

        // rotate linked list
        if (turnOrder->next != nullptr) {
            TurnNode* head = turnOrder;

            turnOrder = turnOrder->next;

            head->next = nullptr;

            TurnNode* tail = turnOrder;

            while (tail->next != nullptr) {
                tail = tail->next;
            }

            tail->next = head;
        }

        // process buildings after turn
        processBuildings();

        // increase turn count
        context.nextTurn();

        // check nếu tại building đã đủ điều kiện win
        if(context.battleEnded) continue;

        // check battle result
        checkEndCondition();
    }
}

void EniesLobbyBattle::processTurn(Character* character) {
    if (character == nullptr || !character->isAlive()) {
        return;
    }

    // LowestHPmember
    context.StrawHat_lowestHP = nullptr;
    for (int i = 0; i < strawHatCount; i++) {
        Character* c = strawHats[i];

        if (!c->isAlive()) continue; // bỏ người chết

        if (context.StrawHat_lowestHP == nullptr || c->getHP() < context.StrawHat_lowestHP->getHP()) {
            context.StrawHat_lowestHP = c;
        }
    }

    Character* targetCharacter = nullptr;
    Building* targetBuilding = nullptr;

    // STRAWHAT TARGET PRIORITY
    if (character->isStrawHat()) {

        // Main Gate
        if (mainGate != nullptr && !mainGate->isDestroyed()) {
            targetBuilding = mainGate;
        }

        // Courthouse
        else if (mainGate != nullptr && courthouse != nullptr &&
                 !courthouse->isDestroyed() &&
                 context.alarmLevel >= 50) {

            targetBuilding = courthouse;
        }

        // Buster Call Ship
        else if (busterCallShip != nullptr &&
                 !busterCallShip->isDestroyed() &&
                 context.busterCallTimer <= 5) {

            targetBuilding = busterCallShip;
        }

        // First alive CP9
        else if (!context.robinRescued || bridge->isDestroyed() || bridge == nullptr) {
            for (int i = 0; i < cp9Count; i++) {
                if (cp9Agents[i]->isAlive()) {
                    targetCharacter = cp9Agents[i];
                    break;
                }
            }
        }

        // BridgeOfHesitation
        else{
            targetBuilding = bridge;
        }
    }

    // CP9 TARGET PRIORITY
    else if (character->isCP9()) {

        for (int i = 0; i < strawHatCount; i++) {
            if (strawHats[i]->isAlive()) {
                targetCharacter = strawHats[i];
                break;
            }
        }
    }

    character->setusedSkill(false);

    // CHOPPER SPECIAL CASE
    if (dynamic_cast<Chopper*>(character) != nullptr)
    {
        Character* lowest = context.StrawHat_lowestHP;

        // thử heal trước
        character->specialSkill(lowest, context);

        // nếu heal thành công thì khỏi làm gì nữa
        if (character->getusedSkill())
        {
            character->endTurn(context);
            return;
        }
    }

    // CHARACTER TARGET
    if (targetCharacter != nullptr) {

        // try using special skill 
        character->specialSkill(targetCharacter, context);

        if(!character->getusedSkill()) 
            // fallback to normal attack
            character->attack(targetCharacter, context);
    }

    // =========================
    // BUILDING TARGET
    // =========================
    else if (targetBuilding != nullptr) {

        // try special skill first
        character->specialSkill(targetBuilding, context);

        if(!character->getusedSkill()) 
            // fallback to normal attack
            character->attack(targetBuilding, context);
    }

    character->endTurn(context);
}

void EniesLobbyBattle::processBuildings() {

    for (int i = 0; i < buildingCount; i++) {
        if (buildings[i] != nullptr && !buildings[i]->isDestroyed()) {
            buildings[i]->applyEffect(context);
        }
    }

}

void EniesLobbyBattle::checkEndCondition() {

    bool strawAlive = false;
    bool cp9Alive = false;

    for (int i = 0; i < strawHatCount; i++) {
        if (strawHats[i]->isAlive()) {
            strawAlive = true;
            break;
        }
    }

    for (int i = 0; i < cp9Count; i++) {
        if (cp9Agents[i]->isAlive()) {
            cp9Alive = true;
            break;
        }
    }

    // Robin rescued + escape thành công
    if (context.escapeProgress >= 100 && context.robinRescued) {
        context.battleEnded = true;
        context.resultCode = "STRAW_HAT_WIN";
        return;
    }

    // Buster call
    if (context.busterCallTimer <= 0 && context.turnCount > 0) {
        context.battleEnded = true;
        context.resultCode = "BUSTER_CALL";
        return;
    }

    // Straw Hats thua
    if (!strawAlive) {
        context.battleEnded = true;
        context.resultCode = "CP9_WIN";
        return;
    }

    // CP9 thua
    if (!cp9Alive) {
        context.battleEnded = true;
        context.resultCode = "STRAW_HAT_WIN_BY_DEFEAT_CP9";
        return;
    }

    // max turn
    if (context.turnCount >= maxTurns) {
        context.battleEnded = true;
        context.resultCode = "TIME_OUT";
    }
}

string EniesLobbyBattle::getResult() const {
    return context.resultCode + " " +
           to_string(context.turnCount) + " " +
           to_string(context.morale) + " " +
           to_string(context.alarmLevel) + " " +
           to_string(context.rescueProgress) + " " +
           to_string(context.escapeProgress) + " " +
           to_string(context.busterCallTimer);
}

/*
 * TurnNode
 */

TurnNode::TurnNode(Character *c)
{
    character_data = c;
    next = NULL;
}





