#include "buff.h"
#include "cube.h"

Buff::Buff() {
    enabled = 0;
    dismissed = false;
    category = 0;

    x = 0;
    y = 0;
    size = size_easymode*0.9;

    switch_with_category();
    picture.load(":/buffs/picture/time.png");
}

Buff::Buff(int category){
    if(category == 0 || category == 1 || category == 2 || category == 3 || category == 4)
        this -> category = category;
    enabled = false;
    switch_with_category();
}
Buff::~Buff(){
}

double Buff::get_x(){
    return x;
}
double Buff::get_y(){
    return y;
}
int Buff::get_category(){
    return category;
}
int Buff::get_enabled(){
    return enabled;
}
bool Buff::get_dismissed(){
    return dismissed;
}
double Buff::get_size(){
    return size;
}
QPixmap Buff::get_picture(){
    return picture;
}

void Buff::set_x(double x){
    this -> x = x;
}
void Buff::set_y(double y){
    this -> y = y;
}

void Buff::set_category(int category){
    if(category == 0 || category == 1 || category == 2 || category == 3 || category == 4)
        this -> category = category;
    switch_with_category();
}
void Buff::set_level(int level){
    this -> level = level;
    switch(level){
    case 0:
        size = size_easymode*0.9;break;
    case 1:
        size = size_hardmode*0.9;break;
    case 2:
        size = size_chaosmode*0.9;break;
    default:
        break;
    }
}
void Buff::set_enabled(int enabled){
    this -> enabled = enabled;
}
void Buff::set_dismissed(bool dismissed){
    this -> dismissed = dismissed;
}

void Buff::switch_with_category(){
    switch(category){
    case 0:
        picture.load(":/buffs/picture/time.png");
        break;
    case 1:
        picture.load(":/buffs/picture/shuffle.png");
        break;
    case 2:
        picture.load(":/buffs/picture/hint.png");
        break;
    case 3:
        picture.load(":/buffs/picture/freeze.png");
        break;
    case 4:
        picture.load(":/buffs/picture/dizzy.png");
        break;
    default:
        picture.load(":/buffs/picture/time.png");
        break;
    }
}

void Buff::saveBuff(int buffnumber, QJsonObject &jsonObject){
    QString number(QString::number(buffnumber));

    jsonObject["level/Buff" + number] = level;
    jsonObject["gamemode/Buff" + number] = gamemode;
    jsonObject["enabled/Buff" + number] = enabled;
    jsonObject["x/Buff" + number] = x;
    jsonObject["y/Buff" + number] = y;
    jsonObject["size/Buff" + number] = size;
    jsonObject["dismissed/Buff" + number] = dismissed;
    jsonObject["category/Buff" + number] = category;
}
void Buff::loadBuff(int buffnumber, QJsonObject &jsonObject){
    QString number(QString::number(buffnumber));

    dismissed = jsonObject["dismissed/Character" + number].toBool();
    x = jsonObject["x/Buff" + number].toDouble();
    y = jsonObject["y/Buff" + number].toDouble();
    size = jsonObject["size/Buff" + number].toDouble();
    enabled = jsonObject["enabled/Buff" + number].toInt();
    gamemode = jsonObject["gamemode/Buff" + number].toInt();
    set_category(jsonObject["category/Buff" + number].toInt());
    set_level(jsonObject["level/Buff" + number].toInt());
}
