#pragma once

#include <QObject>
#include <QWidget>
#include <QPainter>
#include <QSettings>
#include <QBuffer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

#define size_easymode 45.0
#define size_hardmode 28.0
#define size_chaosmode 22.0

class Cube : public QWidget
{
    Q_OBJECT

public:
    Cube(QWidget *parent = nullptr);
    Cube(const Cube &sourceCube);
    ~Cube();
    bool matched;//表示涂色时成对出现

    void set_assistant(bool assistant);
    void set_category(int category);
    void set_level(int level);
    void set_x(double x);
    void set_y(double y);
    void set_cleared(bool flag);
    void set_hint(bool hint);

    void set_target(bool target);//将target_by_A与target_by_B统一设置成某个值
    void set_target_by_A(bool target);//设置选定/未选定状态
    void set_target_by_B(bool target);//设置选定/未选定状态
    void target_by_A_switch();
    void target_by_B_switch();

    bool get_assistant();
    QColor get_color();
    int get_size();
    double get_x();
    double get_y();
    bool get_target_by_A();
    bool get_target_by_B();

    int get_category();
    bool get_cleared();
    bool get_hint();
    QPixmap get_picture();

    void saveCube(int cubenumber, QJsonObject &jsonObject);
    void loadCube(int cubenumber, QJsonObject &jsonObject);

    Cube operator= (const Cube& source);

private:
    bool assistant;//false表示map地图方块，true表示assistant辅助方块（布于map地图方块周围一圈）
    int level;//0-2
    int category;//0-2或0-4或0-6
    double size;//方块的1/2边长，easy模式下为30，hard模式下为10，chaos模式下为5
    double x;
    double y;
    bool target_by_A;//表示是否被玩家A选中
    bool target_by_B;//表示是否被玩家B选中

    bool cleared;//记录是否已被消除
    bool hint;//表示是否被提示
    QPixmap picture;

    QColor color;

    void color_switch_with_target();
};
