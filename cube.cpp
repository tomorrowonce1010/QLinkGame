#include "cube.h"

Cube::Cube(QWidget *parent)
    : QWidget{parent}
{
    assistant = true;//默认为辅助方块
    matched = false;
    //初始默认为easy模式

    level = 0;
    size = size_easymode;

    category = 0;//初始默认为第0种
    color.setRgb(255,153,193,210);//同category
    x = 0;
    y = 0;
    target_by_A = false;
    target_by_B = false;

    cleared = false;
    hint = false;
    picture.load(":/cubes/picture/1-mouse.png");
}
Cube::Cube(const Cube& sourceCube){
    this->assistant = sourceCube.assistant;
    this->level = sourceCube.level;
    this->category = sourceCube.category;
    this->size = sourceCube.size;
    this->x = sourceCube.x;
    this->y = sourceCube.y;
    this->target_by_A = sourceCube.target_by_A;
    this->target_by_B = sourceCube.target_by_B;
    this->cleared = sourceCube.cleared;
    this->color = sourceCube.color;
    this->hint = sourceCube.hint;
    this->picture = sourceCube.picture;
}

Cube Cube::operator=(const Cube& sourceCube){
    this->assistant = sourceCube.assistant;
    this->level = sourceCube.level;
    this->category = sourceCube.category;
    this->size = sourceCube.size;
    this->x = sourceCube.x;
    this->y = sourceCube.y;
    this->target_by_A = sourceCube.target_by_A;
    this->target_by_B = sourceCube.target_by_B;
    this->cleared = sourceCube.cleared;
    this->color = sourceCube.color;
    this->hint = sourceCube.hint;
    this->picture = sourceCube.picture;
    return this;
}

Cube::~Cube(){}

void Cube::set_assistant(bool assistant){
    this -> assistant = assistant;
}
void Cube::set_category(int category){
    this -> category = category;
    switch(category){
    case 0: picture.load(":/cubes/picture/1-mouse.jpg");   break;
    case 1: picture.load(":/cubes/picture/2-rabbit.jpg");   break;
    case 2: picture.load(":/cubes/picture/3-dog.jpg");   break;
    case 3: picture.load(":/cubes/picture/4-mouse.jpg");   break;
    case 4: picture.load(":/cubes/picture/5-UNO.jpg");   break;
    case 5: picture.load(":/cubes/picture/6-ghost.jpg");   break;
    case 6: picture.load(":/cubes/picture/7-smile.jpg");   break;
    case 7: picture.load(":/cubes/picture/8-cake.jpg");   break;
    case 8: picture.load(":/cubes/picture/9-luckymachine.jpg");   break;
    default:break;
    }
}

void Cube::set_level(int level){
    this -> level = level;
    switch(level){
    case 0:
        size = size_easymode;break;
    case 1:
        size = size_hardmode;break;
    case 2:
        size = size_chaosmode;break;
    default:
        break;
    }
}
bool Cube::get_assistant(){
    return assistant;
}
QColor Cube::get_color(){
    return color;
}
int Cube::get_size(){
    return size;
}
void Cube::set_x(double x){
    this -> x = x;
}
void Cube::set_y(double y){
    this -> y = y;
}
void Cube::set_cleared(bool flag){
    this -> cleared = flag;
}
void Cube::set_hint(bool hint){
    this -> hint = hint;
}
double Cube::get_x(){
    return x;
}
double Cube::get_y(){
    return y;
}
bool Cube::get_target_by_A(){
    return target_by_A;
}
bool Cube::get_target_by_B(){
    return target_by_B;
}
int Cube::get_category(){
    return category;
}
bool Cube::get_cleared(){
    return cleared;
}
bool Cube::get_hint(){
    return hint;
}
QPixmap Cube::get_picture(){
    return picture;
}
void Cube::set_target(bool target){
    target_by_A = target;
    target_by_B = target;
}
void Cube::set_target_by_A(bool target){
    this -> target_by_A = target;
    color_switch_with_target();
    target_by_B = false;
}
void Cube::set_target_by_B(bool target){
    this -> target_by_B = target;
    color_switch_with_target();
    target_by_A = false;
}
void Cube::target_by_A_switch(){
    target_by_A = !target_by_A;
    if(target_by_A == true) target_by_B = false;
    color_switch_with_target();
}
void Cube::target_by_B_switch(){
    target_by_B = !target_by_B;
    if(target_by_B == true) target_by_A = false;
    color_switch_with_target();
}
void Cube::color_switch_with_target(){
    if(target_by_A == true){
        color.setRgb(230,78,64,139);//设置被玩家A选定状态下的cube颜色
    }else if(target_by_B == true){
        color.setRgb(133,164,78,145);//设置被玩家B选定状态下的cube颜色
    }else//未选定状态下，cube颜色随原类别而定
        switch(category){
        case 0: picture.load(":/cubes/picture/1-mouse.jpg");   break;
        case 1: picture.load(":/cubes/picture/2-rabbit.jpg");   break;
        case 2: picture.load(":/cubes/picture/3-dog.jpg");   break;
        case 3: picture.load(":/cubes/picture/4-mouse.jpg");   break;
        case 4: picture.load(":/cubes/picture/5-UNO.jpg");   break;
        case 5: picture.load(":/cubes/picture/6-ghost.jpg");   break;
        case 6: picture.load(":/cubes/picture/7-smile.jpg");   break;
        case 7: picture.load(":/cubes/picture/8-cake.jpg");   break;
        case 8: picture.load(":/cubes/picture/9-luckymachine.jpg");   break;
        default:break;
        }
}
void Cube::saveCube(int cubenumber, QJsonObject &jsonObject){
    QString number(QString::number(cubenumber));

    jsonObject["level/Cube" + number] = level;
    jsonObject["assistant/Cube" + number] = assistant;
    jsonObject["cleared/Cube" + number] = cleared;
    jsonObject["target_by_A/Cube" + number] = target_by_A;
    jsonObject["target_by_B/Cube" + number] = target_by_B;
    jsonObject["x/Cube" + number] = x;
    jsonObject["y/Cube" + number] = y;
    jsonObject["size/Cube" + number] = size;
    jsonObject["hint/Cube" + number] = hint;
    jsonObject["category/Cube" + number] = category;
    jsonObject["color/red/Cube" + number] = color.red();
    jsonObject["color/green/Cube" + number] = color.green();
    jsonObject["color/blue/Cube" + number] = color.blue();
    jsonObject["color/alpha/Cube" + number] = color.alpha();
}
void Cube::loadCube(int cubenumber, QJsonObject &jsonObject){
    QString number(QString::number(cubenumber));
    int red = jsonObject["color/red/Cube"  + number].toInt();
    int green = jsonObject["color/green/Cube"  + number].toInt();
    int blue = jsonObject["color/blue/Cube"  + number].toInt();
    int alpha = jsonObject["color/alpha/Cube"  + number].toInt();
    color.setRgb(red,green,blue,alpha);

    matched = true;
    target_by_A = jsonObject["target_by_A/Cube" + number].toBool();
    target_by_B = jsonObject["target_by_B/Cube" + number].toBool();
    assistant = jsonObject["assistant/Cube" + number].toBool();
    x = jsonObject["x/Cube" + number].toDouble();
    y = jsonObject["y/Cube" + number].toDouble();
    size = jsonObject["size/Cube" + number].toDouble();
    cleared = jsonObject["cleared/Cube" + number].toBool();
    hint = jsonObject["hint/Cube" + number].toBool();
    set_category(jsonObject["category/Cube" + number].toInt());
    set_level(jsonObject["level/Cube" + number].toInt());
}
