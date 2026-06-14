#pragma once

#include <QWidget>
#include <QKeyEvent>
#include <QPainter>
#include <QSettings>
#include <QBuffer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>


#define page_width 800
#define page_height 800

class Character : public QWidget
{
    Q_OBJECT
public:
    explicit Character(QWidget *parent = nullptr);
    QColor get_color();
    double get_R();
    double get_x();
    double get_y();
    int get_movingdirection();
    bool get_frozen();
    bool get_dizzy();
    QPixmap get_picture();
    int get_category();

    void set_movingdirection(int movingdirection);
    void movingdirection_switch();
    void set_movingspeed(double speed_x, double speed_y);
    void set_x(double x);
    void set_y(double y);
    void set_frozen(bool frozen);
    void set_dizzy(bool dizzy);
    void set_category(int category);
    void set_level(int level);

    void updatePosition();

    void saveCharacter(int characternumber, QJsonObject &jsonObject);
    void loadCharacter(int characternumber, QJsonObject &jsonObject);


private:
    int level;
    int movingdirection;//0表示静止，1(W)表示向上运动，2(A)表示向左运动，3(S)表示向下运动，4(D)表示向右运动
    double movingspeed_x;
    double movingspeed_y;
    double x;//圆心横坐标
    double y;//圆心纵坐标
    double size;
    bool frozen;
    bool dizzy;

    QColor color;
    int category;
    QPixmap picture;
};
