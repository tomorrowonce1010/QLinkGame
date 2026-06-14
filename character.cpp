#include "character.h"

#define size_easymode 24.0
#define size_hardmode 18.0
#define size_chaosmode 15.0

Character::Character(QWidget *parent)
    : QWidget{parent}
{
    movingdirection = 0;//初始默认静止
    movingspeed_x = page_width / 800.0;
    movingspeed_y = page_height / 800.0;
    x = page_width * (-20) / 50;
    y = page_height * (22) / 50;
    size = 20.0;
    color.setRgb(255,230,187,255);
    frozen = false;
    dizzy = false;

    category = 0;
    picture.load(":/characters/picture/irasutoya.png");
    level = 0;
}

void Character::set_movingdirection(int movingdirection){
    this -> movingdirection = movingdirection;
}
void Character::movingdirection_switch(){
    switch(movingdirection){
    case 0: break;
    case 1: movingdirection = 3; break;
    case 2: movingdirection = 4; break;
    case 3: movingdirection = 1; break;
    case 4: movingdirection = 2; break;
    default: break;
    }
}
void Character::updatePosition() {
    if(movingdirection == 1){
        y -= movingspeed_y; // 向上移动1个像素
        if (y < (page_height / 2 + size)*(-1)) { // 重置位置
            y = page_height / 2 + size;
        }
        update(); // 触发重绘
    }else if(movingdirection == 2){
        x -= movingspeed_x; // 向左移动1个像素
        if (x < (page_width / 2 + size)*(-1)) { // 重置位置
            x = page_width / 2 + size;
        }
        update(); // 触发重绘
    }else if(movingdirection == 3){
        y += movingspeed_y; // 向下移动1个像素
        if (y > page_height / 2 + size) { // 重置位置
            y = (page_height / 2 + size)*(-1);
        }
        update(); // 触发重绘
    }else if(movingdirection == 4){
        x += movingspeed_x; // 向右移动1个像素
        if (x > page_width / 2 + size) { // 重置位置
            x = (page_width / 2 + size)*(-1);
        }
        update(); // 触发重绘
    }
}

QColor Character::get_color(){
    return color;
}
double Character::get_R(){
    return size;
}
double Character::get_x(){
    return x;
}
double Character::get_y(){
    return y;
}
int Character::get_movingdirection(){
    return movingdirection;
}
bool Character::get_frozen(){
    return frozen;
}
bool Character::get_dizzy(){
    return dizzy;
}
QPixmap Character::get_picture(){
    return picture;
}
int Character::get_category(){
    return category;
}
void Character::set_movingspeed(double speed_x, double speed_y){
    movingspeed_x = speed_x;
    movingspeed_y = speed_y;
}
void Character::set_x(double x){
    this -> x = x;
}
void Character::set_y(double y){
    this -> y = y;
}
void Character::set_frozen(bool frozen){
    if (this->frozen == frozen)
        return;
    this -> frozen = frozen;
    movingdirection = 0;
}
void Character::set_dizzy(bool dizzy){
    this -> dizzy = dizzy;
    movingdirection_switch();
}
void Character::set_category(int category){
    this -> category = category;
    switch(category){
    case 0:
        picture.load(":/characters/picture/irasutoya.png");
        color.setRgb(255,230,187,255);
        break;
    case 1:
        picture.load(":/characters/picture/cat.png");
        color.setRgb(255,214,225,255);
        break;
    case 2:
        picture.load(":/characters/picture/black_cat.png");
        color.setRgb(39,39,54,255);
        break;
    case 3:
        picture.load(":/characters/picture/choco_icecream.png");
        color.setRgb(104,45,33,255);
        break;
    case 4:
        picture.load(":/characters/picture/snowman.png");
        color.setRgb(255,255,255,255);
        break;
    default:break;
    }
}
void Character::set_level(int level){
    switch(level){
    case 0: this->level = level; size = size_easymode; break;
    case 1: this->level = level; size = size_hardmode; break;
    case 2: this->level = level; size = size_chaosmode; break;
    default:break;
    }
}

void Character::saveCharacter(int characternumber, QJsonObject &jsonObject){
    QString number = (characternumber == 0) ? "A" : "B";

    jsonObject["level/Character" + number] = level;
    jsonObject["movingspeed_x/Character" + number] = movingspeed_x;
    jsonObject["movingspeed_y/Character" + number] = movingspeed_y;
    jsonObject["x/Character" + number] = x;
    jsonObject["y/Character" + number] = y;
    jsonObject["size/Character" + number] = size;
    jsonObject["frozen/Character" + number] = frozen;
    jsonObject["dizzy/Character" + number] = dizzy;
    jsonObject["category/Character" + number] = category;
    jsonObject["color/red/Character" + number] = color.red();
    jsonObject["color/green/Character" + number] = color.green();
    jsonObject["color/blue/Character" + number] = color.blue();
    jsonObject["color/alpha/Character" + number] = color.alpha();
}
void Character::loadCharacter(int characternumber,QJsonObject &jsonObject){
    QString number = characternumber == 0 ? "A" : "B";

    int red = jsonObject["color/red/Character"  + number].toInt();
    int green = jsonObject["color/green/Character"  + number].toInt();
    int blue = jsonObject["color/blue/Character"  + number].toInt();
    int alpha = jsonObject["color/alpha/Character"  + number].toInt();
    color.setRgb(red,green,blue,alpha);

    set_level(jsonObject["level/Character" + number].toInt());
    movingdirection = 0;
    movingspeed_x = jsonObject["movingspeed_x/Character" + number].toDouble();
    movingspeed_y = jsonObject["movingspeed_y/Character" + number].toDouble();
    x = jsonObject["x/Character" + number].toDouble();
    y = jsonObject["y/Character" + number].toDouble();
    size = jsonObject["size/Character" + number].toDouble();
    frozen = jsonObject["frozen/Character" + number].toBool();
    dizzy = jsonObject["dizzy/Character" + number].toBool();
    set_category(jsonObject["category/Character" + number].toInt());
}
