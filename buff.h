#pragma once

#include <QColor>
#include <QLabel>
#include <QSettings>
#include <QBuffer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>


class Buff
{
public:
    Buff();
    Buff(int category);
    ~Buff();

    double get_x();
    double get_y();
    int get_category();
    int get_enabled();
    bool get_dismissed();
    double get_size();
    QPixmap get_picture();

    void set_x(double x);
    void set_y(double y);
    void set_level(int level);
    void set_category(int category);
    void set_enabled(int enabled);
    void set_dismissed(bool dismissed);

    void saveBuff(int buffnumber, QJsonObject &jsonObject);
    void loadBuff(int buffnumber, QJsonObject &jsonObject);

private:
    int category;//0: +1s 1:shuffle 2:hint 3:freeze 4:dizzy
    int gamemode;//0: 单人 1：双人
    int level;
    int enabled;//表示是否启用。0：未启用，1：被玩家A启用，2：被玩家B启用
    bool dismissed;//表示是否禁用

    double x;
    double y;//表示位置坐标

    void switch_with_category();

    double size;
    QPixmap picture;

};
