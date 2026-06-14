#pragma once

#include <QWidget>
#include <QTimer>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>

#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QPlainTextEdit>

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>


#include <vector>

#include "cube.h"
#include "character.h"
#include "path.h"
#include "buff.h"

class RandomMap : public QWidget
{
    Q_OBJECT

public:
    RandomMap(QWidget *parent = nullptr);
    ~RandomMap();
    bool match(int CubeAnumber_in_Cubes, int CubeBnumber_in_Cubes, std::vector<int> *points);
    Cube* Cubes;
    Cube** Map_Cubes;
    int mapheight;//地图高4,10,16
    int mapwidth;//地图宽5,12,20

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void updateGame();
    void startTimer();
    void updateTimer();
    void updatehint();
    void updatefreeze();
    void updateAdizzy();
    void updateBdizzy();

private:
    bool game_running;
    bool game_paused;
    int gamemode;//0:单人模式 1:双人模式

    int level;//地图层级(0-easy-4x4,1-hard-10x10,2-chaos-20x20)


    int cubenum;//制图方块数量20,120,320
    int cube_categories;//方块种类数量3,5,7
    int buffnum;//道具数量1,3,6
    int gradeA;
    int gradeB;
    int bonus_basic;
    QFont font;

    QColor BackgroundColor;


    Character characterA;
    Character characterB;//仅在双人模式中使用
    int characterA_cates;
    int characterB_cates;


    Buff* Buffs;
    std::vector<Path> Paths;
    std::vector<Cube> Cubes_Just_Cleared;
    QLabel *stateLabel;
    QLabel *gradeALabel;
    QLabel *gradeBLabel;

    QPushButton *startButton;
    QPushButton *pauseButton;

    QPushButton *choosemodeButton;
    QPushButton *chooselevelButton;
    QPushButton *homeButton;
    QPushButton *restartButton;
    QPushButton *choosecharacterAButton;
    QPushButton *choosecharacterBButton;

    QMenuBar *menubar;
    QMenu *menuFile;
    QAction *actionOpen;
    QAction *actionSave;

    QLabel *hinttimerLabel;
    QTimer *hint_timer;
    int hinttimeLeft;

    QTimer *game_timer;
    QLabel *timerLabel;
    int timeLeft;
    bool game_time_over;
    bool first_game;
    bool before_start;

    QTimer *freeze_timer;
    QTimer *Adizzy_timer;
    QTimer *Bdizzy_timer;

    bool Awin;
    bool Bwin;
    bool game_over;

    QString formatTime(int seconds);
    QString formatGrade(int grade);

    void characterA_cate_decide();
    void characterB_cate_decide();
    void back_to_start_page();
    void restart();

    void cube_generate();
    void buff_generate();

    void mode_transform();
    void level_transform();

    void choose_cube(Character &character, int characternumber);//选中方块 characternumber=0:A characternumber=1:B
    void touch_buff(Character &character, int characternumber);//选中道具

    //用于判断一对选中方块是否匹配
    bool match_cube();//判断一对选中方块是否匹配
    bool solvable();
    void check_game_state();
    void togglePause();

    void save();
    void open();


    void saveCubes(QJsonObject &jsonObject);
    void loadCubes(QJsonObject &jsonObject);
    void saveBuffs(QJsonObject &jsonObject);
    void loadBuffs(QJsonObject &jsonObject);

    void use_buff();
    void buff_more_time();
    void buff_shuffle();
    void buff_hint_start();
    void buff_freeze_start(int using_character);//=0:A =1:B
    void buff_dizzy_start(int using_character);//=0:A =1:B
    void freeze_reset();
    void Adizzy_reset();
    void Bdizzy_reset();

    int upper_cube(int current_cube);
    int down_cube(int current_cube);
    int left_cube(int current_cube);
    int right_cube(int current_cube);
    bool cube_could_be_choosen(int current_cube);

};
