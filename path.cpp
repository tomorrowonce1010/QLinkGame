#include "path.h"

Path::Path(QWidget *parent)
    : QWidget{parent}
{
    color.setRgb(233,144,23,255);
    characterNumber = 0;
}
Path::Path(const Path& path){
    set_points(path.points);
    set_characterNumber(path.characterNumber);
}
Path::~Path(){ }

void Path::set_points(std::vector<int> points){
    this->points = points;
}
std::vector<int> Path::get_points(){
    return points;
}
void Path::set_characterNumber(int characterNumber){
    this -> characterNumber = characterNumber;

}
int Path::get_characterNumber(){
    return characterNumber;
}
