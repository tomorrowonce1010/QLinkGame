#include "randommap.h"

#include <QDebug>
#include <QPainter>
#include <QTime>
#include <QTimer>
#include <QKeyEvent>
#include <vector>
#include <QLabel>
#include <QFont>
#include <QPalette>
#include <QVBoxLayout>
#include <cstdlib> // for rand() and srand()
#include <ctime>   // for time()
#include <QFontDatabase>

#define mapheight_easymode 4
#define mapheight_hardmode 8
#define mapheight_chaosmode 12

#define mapwidth_easymode 4
#define mapwidth_hardmode 10
#define mapwidth_chaosmode 14

#define cubenum_easymode 16
#define cubenum_hardmode 80
#define cubenum_chaosmode 168

#define cube_cates_easymode 3
#define cube_cates_hardmode 6
#define cube_cates_chaosmode 9

#define movingspeed_basic_easymode 1.3
#define movingspeed_basic_hardmode 1.1
#define movingspeed_basic_chaosmode 0.9

#define timeLeft_easymode 30
#define timeLeft_hardmode 150
#define timeLeft_chaosmode 360

#define timeLeft_shown_easymode "00:30"
#define timeLeft_shown_hardmode "02:30"
#define timeLeft_shown_chaosmode "06:00"

#define buffnum_easymode 2
#define buffnum_hardmode 4
#define buffnum_chaosmode 6

#define extra_time_easymode 10
#define extra_time_hardmode 30
#define extra_time_chaosmode 60

#define hint_time_easymode 10
#define hint_time_hardmode 20
#define hint_time_chaosmode 30

#define freezeTime_easymode 3
#define freezeTime_hardmode 5
#define freezeTime_chaosmode 7

#define dizzyTime_easymode 4
#define dizzyTime_hardmode 7
#define dizzyTime_chaosmode 10

#define grade_increase 100

#define bonus_basic_easymode 10
#define bonus_basic_hardmode 50
#define bonus_basic_chaosmode 100

RandomMap::RandomMap(QWidget *parent)
    : QWidget(parent)
{
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, QOverload<>::of(&RandomMap::updateGame));
    timer->start(10);//意为每过10ms，timer会产生一个timeout事件（更新一次）
    setWindowTitle(tr("Link Game"));//设置页面名称
    resize(page_width, page_height);//设置页面大小

    QFontDatabase::addApplicationFont(":/fonts/font/PixeloidSans-Bold.ttf");

    BackgroundColor.setRgb(156,210,240,96);
    font.setFamily("Pixeloid Sans"); // 设置字体
    font.setPointSize(25); // 设置字号
    font.setBold(false);// 设置粗体

    stateLabel = new QLabel("", this);
    stateLabel->setGeometry(40, 95, 720, 200);
    stateLabel->setFont(font);
    stateLabel->setStyleSheet("QLabel {"
                              "color: #fff0b0;"            // 字体颜色
                              "}");
    font.setPointSize(19); // 设置字号


    // 设置字体颜色
    game_running = false;
    game_paused = false;
    game_over = false;

    gamemode = 0;//默认单人模式

    level = 0;
    mapheight = mapheight_easymode;
    mapwidth = mapwidth_easymode;
    cubenum = cubenum_easymode;
    cube_categories = cube_cates_easymode;
    characterA.set_movingspeed(movingspeed_basic_easymode*page_width / 800.0,
                               movingspeed_basic_easymode*page_height / 800.0);
    characterB.set_movingspeed(movingspeed_basic_easymode*page_width / 800.0,
                               movingspeed_basic_easymode*page_height / 800.0);
    characterA_cates = 0;
    characterB_cates = 0;
    buffnum = buffnum_easymode;
    timeLeft = timeLeft_easymode;
    hinttimeLeft = hint_time_easymode;
    bonus_basic = bonus_basic_easymode;
    gradeA = 0;
    gradeB = 0;
    first_game = true;
    before_start = true;
    Awin = false;
    Bwin = false;


    menubar = new QMenuBar(this);
    menubar->setGeometry(10,720,140,30);

    menuFile = new QMenu(menubar);
    menuFile->setTitle("File...");
    menuFile->setGeometry(20,710,70,40);

    menubar->addAction(menuFile->menuAction());
    menubar->setStyleSheet("QMenuBar {"
                           "color: #40342d;"            // 字体颜色
                           "background-color: #8cccfa;" // 背景样式
                           "border-radius: 20px;"      // 圆角
                           "border: 4px solid #4f3131;" //边框颜色
                           "border-radius: 20px;" // 边框圆角
                           "padding: 10px;"// 内边距
                           "}");
    menubar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    menubar->setFixedWidth(140); // 设置固定宽度
    menubar->setFixedHeight(50);


    actionOpen = new QAction(this);
    actionSave = new QAction(this);
    actionOpen->setText("Open");
    actionSave->setText("Save");
    menuFile->addAction(actionOpen);
    menuFile->addAction(actionSave);
    QFont menuFont = menuFile->font();
    menuFont = font;
    menuFile->setFont(menuFont);
    menuFile->setStyleSheet("QMenu { background-color: #8cccfa; color: #40342d; "
                            " padding: 10px; "
                            "border-radius: 20px;"      // 圆角
                            "border: 4px solid #4f3131;" //边框颜色
                            "border-radius: 20px; }" // 边框圆角

                            "QMenu:selected { background-color: #6d89c2; }");
    actionSave->setEnabled(false);
    actionSave->setVisible(false);
    menubar->setFont(font);
    menuFile->setFont(font);


    QObject::connect(actionOpen, &QAction::triggered, this, &RandomMap::open);
    QObject::connect(actionSave, &QAction::triggered, this, &RandomMap::save);

    //生成方块
    Cubes = new Cube[(mapwidth+2)*(mapheight+2)];
    Map_Cubes = new Cube*[cubenum];//该数组储存指向每一个地图方块的指针
    for(int i = 1; i <= mapheight; i++){
        for(int j = 1; j <= mapwidth; j++){
            Cubes[i *(mapwidth + 2) + j].set_assistant(false);//设置地图方块
            Map_Cubes[(i-1)*mapwidth+j-1] = &Cubes[i*(mapwidth+2)+j];
        }
    }
    cube_generate();
    //生成道具，设置道具类型与位置
    Buffs = new Buff[buffnum];
    for(int i = 0; i < buffnum; i++)
        Buffs[i].set_level(level);
    buff_generate();


    // 创建start按钮
    startButton = new QPushButton("Start", this);
    startButton->setGeometry(50,570,300,60);
    connect(startButton, &QPushButton::clicked, this, &RandomMap::startTimer);
    startButton->setFont(font);
    startButton->setStyleSheet("QPushButton {"
                               "color: #fff0bf;"            // 字体颜色
                               "background-color: #f56e4b;" // 背景样式
                               "border-radius: 20px;"      // 圆角
                               "border: 4px solid #4f3131;" //边框颜色
                               "border-radius: 20px;" // 边框圆角
                               "padding: 10px;"// 内边距
                               "}"
                               "QPushButton:hover {"
                               "background-color: #cc5b3f;" // 悬停时背景颜色
                               "}");

    // 创建pause按钮
    pauseButton = new QPushButton("Pause", this);
    pauseButton->setGeometry(50,570,300,60);
    connect(pauseButton, &QPushButton::clicked, this, &RandomMap::togglePause);
    pauseButton->setFont(font);
    pauseButton->setEnabled(false);
    pauseButton->setStyleSheet("QPushButton {"
                               "color: #fff0bf;"            // 字体颜色
                               "background-color: #ff9ea9;" // 背景样式
                               "border-radius: 20px;"      // 圆角
                               "border: 4px solid #4f3131;" //边框颜色
                               "border-radius: 20px;" // 边框圆角
                               "padding: 10px;"// 内边距
                               "}"
                               "QPushButton:hover {"
                               "background-color: #d1828b;" // 悬停时背景颜色
                               "}");

    //创建choosemode按钮
    choosemodeButton = new QPushButton("Single Mode", this);
    choosemodeButton->setGeometry(50, 640,300,60);
    connect(choosemodeButton, &QPushButton::clicked, this, &RandomMap::mode_transform);
    choosemodeButton->setFont(font);
    choosemodeButton->setStyleSheet("QPushButton {"
                                    "color: #40342d;"            // 字体颜色
                                    "background-color: #fff0b0;" // 背景样式
                                    "border-radius: 20px;"      // 圆角
                                    "border: 4px solid #4f3131;" //边框颜色
                                    "border-radius: 20px;" // 边框圆角
                                    "padding: 10px;"// 内边距
                                    "}"
                                    "QPushButton:hover {"
                                    "background-color: #e6d89e;" // 悬停时背景颜色
                                    "}");

    //创建chooselevel按钮
    chooselevelButton = new QPushButton("Easy Mode",this);
    chooselevelButton->setGeometry(450, 640, 300, 60);
    connect(chooselevelButton, &QPushButton::clicked, this, &RandomMap::level_transform);
    chooselevelButton->setFont(font);
    chooselevelButton->setStyleSheet("QPushButton {"
                                     "color: #40342d;"            // 字体颜色
                                     "background-color: #fff0b0;" // 背景样式
                                     "border-radius: 20px;"      // 圆角
                                     "border: 4px solid #4f3131;" //边框颜色
                                     "border-radius: 20px;" // 边框圆角
                                     "padding: 10px;"// 内边距
                                     "}"
                                     "QPushButton:hover {"
                                     "background-color: #e6d89e;" // 悬停时背景颜色
                                     "}");

    //创建home按钮
    homeButton = new QPushButton("Home",this);
    homeButton->setGeometry(450, 500, 300, 60);
    connect(homeButton, &QPushButton::clicked, this, &RandomMap::back_to_start_page);
    homeButton->setFont(font);
    homeButton->hide();
    homeButton->setEnabled(false);
    homeButton->setStyleSheet("QPushButton {"
                              "color: #40342d;"            // 字体颜色
                              "background-color: #fff0b0;" // 背景样式
                              "border-radius: 20px;"      // 圆角
                              "border: 4px solid #4f3131;" //边框颜色
                              "border-radius: 20px;" // 边框圆角
                              "padding: 10px;"// 内边距
                              "}"
                              "QPushButton:hover {"
                              "background-color: #e6d89e;" // 悬停时背景颜色
                              "}");

    //创建restart按钮
    restartButton = new QPushButton("Restart",this);
    restartButton->setGeometry(50, 500, 300, 60);
    connect(restartButton, &QPushButton::clicked, this, &RandomMap::restart);
    restartButton->setFont(font);
    restartButton->hide();
    restartButton->setEnabled(false);
    restartButton->setStyleSheet("QPushButton {"
                                 "color: #fff0bf;"            // 字体颜色
                                 "background-color: #f56e4b;" // 背景样式
                                 "border-radius: 20px;"      // 圆角
                                 "border: 4px solid #4f3131;" //边框颜色
                                 "border-radius: 20px;" // 边框圆角
                                 "padding: 10px;"// 内边距
                                 "}"
                                 "QPushButton:hover {"
                                 "background-color: #cc5b3f;" // 悬停时背景颜色
                                 "}");

    //创建choosecharacter按钮
    choosecharacterAButton = new QPushButton("Character A:\nirasutoya\nclick to switch",this);
    choosecharacterAButton->setGeometry(500, 200, 185, 90);
    connect(choosecharacterAButton, &QPushButton::clicked, this, &RandomMap::characterA_cate_decide);
    font.setPointSize(11);
    choosecharacterAButton->setFont(font);
    choosecharacterAButton->setStyleSheet("QPushButton {"
                                          "color: #40342d;"            // 字体颜色
                                          "background-color: #fff0b0;" // 背景样式
                                          "border-radius: 20px;"      // 圆角
                                          "border: 4px solid #4f3131;" //边框颜色
                                          "border-radius: 20px;" // 边框圆角
                                          "padding: 10px;"// 内边距
                                          "}"
                                          "QPushButton:hover {"
                                          "background-color: #e6d89e;" // 悬停时背景颜色
                                          "}");
    choosecharacterBButton = new QPushButton("Character B:\nirasutoya\nclick to switch",this);
    choosecharacterBButton->setGeometry(500, 300, 185, 90);
    connect(choosecharacterBButton, &QPushButton::clicked, this, &RandomMap::characterB_cate_decide);
    choosecharacterBButton->setFont(font);
    choosecharacterBButton->hide();
    choosecharacterBButton->setEnabled(false);
    choosecharacterBButton->setStyleSheet("QPushButton {"
                                          "color: #40342d;"            // 字体颜色
                                          "background-color: #fff0b0;" // 背景样式
                                          "border-radius: 20px;"      // 圆角
                                          "border: 4px solid #4f3131;" //边框颜色
                                          "border-radius: 20px;" // 边框圆角
                                          "padding: 10px;"// 内边距
                                          "}"
                                          "QPushButton:hover {"
                                          "background-color: #e6d89e;" // 悬停时背景颜色
                                          "}");

    font.setPointSize(11);

    // 创建标签用于显示时间
    timerLabel = new QLabel(timeLeft_shown_easymode, this);
    game_timer = new QTimer(this);
    connect(game_timer, &QTimer::timeout, this, &RandomMap::updateTimer);
    timerLabel->setGeometry(355,20, 90, 50);
    timerLabel->setFont(font);
    timerLabel->setStyleSheet("QLabel {"
                              "color: #40342d;"            // 字体颜色
                              "background-color: #fff0b0;" // 背景样式
                              "border-radius: 20px;"      // 圆角
                              "border: 4px solid #4f3131;" //边框颜色
                              "border-radius: 20px;" // 边框圆角
                              "padding: 10px;"// 内边距
                              "}");
    // 设置字体与标签背景颜色
    //创建标签用于显示玩家A分数
    gradeALabel = new QLabel("Grade\n" + formatGrade(gradeA), this);
    gradeALabel->setGeometry(10,20, 100, 70);
    gradeALabel->setFont(font);
    gradeALabel->setStyleSheet("QLabel {"
                               "color: #40342d;"            // 字体颜色
                               "background-color: #fff0b0;" // 背景样式
                               "border-radius: 20px;"      // 圆角
                               "border: 4px solid #4f3131;" //边框颜色
                               "border-radius: 20px;" // 边框圆角
                               "padding: 10px;"// 内边距
                               "}");
    //创建标签用于显示玩家B分数
    gradeBLabel = new QLabel("Grade\n" + formatGrade(gradeB), this);
    gradeBLabel->setGeometry(690,20, 100, 70);
    gradeBLabel->setFont(font);
    gradeBLabel->setStyleSheet("QLabel {"
                               "color: #40342d;"            // 字体颜色
                               "background-color: #fff0b0;" // 背景样式
                               "border-radius: 20px;"      // 圆角
                               "border: 4px solid #4f3131;" //边框颜色
                               "border-radius: 20px;" // 边框圆角
                               "padding: 10px;"// 内边距
                               "}");

    //用于显示hint剩余时间的标签
    hinttimerLabel = new QLabel("", this);
    hinttimerLabel->setGeometry(10,180, 100, 50);
    hinttimerLabel->setFont(font);
    // 设置字体颜色
    hinttimerLabel->setStyleSheet("QLabel {"
                                  "color: #40342d;"            // 字体颜色
                                  "background-color: #eb678b;" // 背景样式
                                  "border-radius: 20px;"      // 圆角
                                  "border: 4px solid #4f3131;" //边框颜色
                                  "border-radius: 20px;" // 边框圆角
                                  "padding: 10px;"// 内边距
                                  "}");
    hinttimerLabel->hide();

    hint_timer = new QTimer(this);
    connect(hint_timer, &QTimer::timeout, this, &RandomMap::updatehint);
    freeze_timer = new QTimer(this);
    connect(freeze_timer, &QTimer::timeout, this, &RandomMap::updatefreeze);
    Adizzy_timer = new QTimer(this);
    connect(Adizzy_timer, &QTimer::timeout, this, &RandomMap::updateAdizzy);
    Bdizzy_timer = new QTimer(this);
    connect(Bdizzy_timer, &QTimer::timeout, this, &RandomMap::updateBdizzy);

    srand(static_cast<unsigned int>(time(0)));//为后续随机数生成设置时间种子
    font.setPointSize(21);
}

RandomMap::~RandomMap() {
    delete [] Cubes;
    delete [] Map_Cubes;
    delete [] Buffs;
}

void RandomMap::updateGame(){
    if(before_start == true){
        stateLabel->hide();
        timerLabel->hide();
        gradeALabel->hide();
        gradeBLabel->hide();
        restartButton->hide();
        restartButton->setEnabled(false);
        choosecharacterAButton->show();
        choosecharacterAButton->setEnabled(true);
        homeButton->hide();
        homeButton->setEnabled(false);

        menuFile->setEnabled(true);
        menuFile->menuAction()->setVisible(true);
        actionSave->setEnabled(false);
        actionSave->setVisible(false);

        switch(gamemode){
        case 0: choosemodeButton->setText("Single Mode");break;
        case 1: choosemodeButton->setText("Battle Mode");break;
        default: break;
        }
        switch(level){
        case 0: chooselevelButton->setText("Easy Mode");break;
        case 1: chooselevelButton->setText("Hard Mode");break;
        case 2: chooselevelButton->setText("Chaos Mode");break;
        default: break;
        }

        if(gamemode == 1){
            choosecharacterBButton->show();
            choosecharacterBButton->setEnabled(true);
        }else{
            choosecharacterBButton->hide();
            choosecharacterBButton->setEnabled(false);
        }
    }else{
        stateLabel->show();
        timerLabel->show();
        gradeALabel->show();
        if(gamemode == 1)
            gradeBLabel->show();
        else gradeBLabel->hide();
        restartButton->show();
        restartButton->setEnabled(true);
        choosecharacterAButton->hide();
        choosecharacterAButton->setEnabled(false);
        choosecharacterBButton->hide();
        choosecharacterBButton->setEnabled(false);
    }
    check_game_state();
    if(game_running == true){
        choosemodeButton->hide();
        choosemodeButton->setEnabled(false);
        chooselevelButton->hide();
        chooselevelButton->setEnabled(false);
        startButton->hide();
        startButton->setEnabled(false);
        pauseButton->setGeometry(700,680,90,40);
        font.setPointSize(11);
        pauseButton->setFont(font);
        pauseButton->show();
        pauseButton->setEnabled(true);
        homeButton->setGeometry(700,730,90,40);
        font.setPointSize(11);
        homeButton->setFont(font);
        homeButton->show();
        homeButton->setEnabled(true);
        restartButton->hide();
        restartButton->setEnabled(false);
        menubar->hide();
        menubar->setEnabled(false);
        menuFile->hide();
        menuFile->setEnabled(false);
        menuFile->menuAction()->setVisible(false);

        characterA.updatePosition();//更新人物位置
        choose_cube(characterA, 0);
        touch_buff(characterA, 0);
        if(gamemode == 1){
            characterB.updatePosition();//双人模式下需要更新人物B位置
            choose_cube(characterB, 1);
            touch_buff(characterB, 1);
        }
        use_buff();
        match_cube();
        update();
    }else if(game_paused == true){
        characterA.set_movingdirection(0);
        characterB.set_movingdirection(0);

        choosemodeButton->show();
        choosemodeButton->setEnabled(true);
        chooselevelButton->show();
        chooselevelButton->setEnabled(true);
        pauseButton->setGeometry(50,570,300,60);
        font.setPointSize(17);
        pauseButton->setFont(font);
        pauseButton->show();
        pauseButton->setEnabled(true);
        homeButton->setGeometry(450,570,300,60);
        font.setPointSize(17);
        homeButton->setFont(font);
        homeButton->show();
        homeButton->setEnabled(true);
        homeButton->show();
        homeButton->setEnabled(true);
        restartButton->show();
        restartButton->setEnabled(true);
        menubar->show();
        menubar->setEnabled(true);
        menuFile->setEnabled(true);
        menuFile->menuAction()->setVisible(true);
        actionSave->setEnabled(true);
        actionSave->setVisible(true);
        switch(gamemode){
        case 0: choosemodeButton->setText("Play with friend");break;
        case 1: choosemodeButton->setText("Play Myself");break;
        default: break;
        }

    }else{//游戏结束
        characterA.set_movingdirection(0);
        characterA.set_x(page_width * (-22) / 50);
        characterA.set_y(page_height * (22) / 50);
        characterB.set_movingdirection(0);
        characterB.set_x(page_width * 18 / 50);
        characterB.set_y(page_height * 22 / 50);
        choosemodeButton->show();
        choosemodeButton->setEnabled(true);
        chooselevelButton->show();
        chooselevelButton->setEnabled(true);
        if(game_over){
            switch(gamemode){
            case 0: choosemodeButton->setText("Play with friend");break;
            case 1: choosemodeButton->setText("Play Myself");break;
            default: break;
            }
        }
        startButton->show();
        startButton->setEnabled(true);
        restartButton->hide();
        restartButton->setEnabled(false);

        pauseButton->hide();
        pauseButton->setEnabled(false);

        menubar->show();
        menubar->setEnabled(true);
        menuFile->setEnabled(true);
        menuFile->menuAction()->setVisible(true);

        if(first_game == false && before_start == false) {
            startButton->setText("Play Again");
        }
        if(before_start == true) startButton->setText("Start");
        if(before_start == false){
            homeButton->setGeometry(450,570,300,60);
            font.setPointSize(17);
            homeButton->setFont(font);
            homeButton->show();
            homeButton->setEnabled(true);
        }
    }
    update();//触发重绘
}

void RandomMap::back_to_start_page(){
    //if(Cubes == nullptr || Map_Cubes == nullptr || Buffs == nullptr) return;
    before_start = true;
    game_running = false;
    game_paused = false;
    game_time_over = false;
    first_game = false;
    Cubes = new Cube[(mapheight + 2)*(mapwidth + 2)];//加上周围一圈辅助方块
    Map_Cubes = new Cube*[cubenum];//该数组储存指向每一个地图方块的指针
    for(int i = 1; i <= mapheight; i++){
        for(int j = 1; j <= mapwidth; j++){
            Cubes[i * (mapwidth+2) + j].set_assistant(false);//设置地图方块
            Map_Cubes[(i-1)*mapwidth+j-1] = &Cubes[i*(mapwidth+2)+j];
        }
    }
    //生成道具，设置道具类型与位置
    Buffs = new Buff[buffnum];
    for(int i = 0; i < buffnum; i++)
        Buffs[i].set_level(level);
    buff_generate();

    choosecharacterAButton->show();
    choosecharacterAButton->setEnabled(true);
    choosecharacterBButton->show();
    choosecharacterBButton->setEnabled(true);
}

void RandomMap::restart(){
    first_game = false;
    startTimer();
}

QString RandomMap::formatGrade(int grade){
    QString grade_string;
    return grade_string.number(grade);
}

QString RandomMap::formatTime(int seconds) {
    int minutes = seconds / 60;
    seconds = seconds % 60;
    return QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0'));
}
void RandomMap::startTimer() {
    Awin = false;
    Bwin = false;
    before_start = false;
    game_over = false;
    pauseButton->setText("Pause");
    chooselevelButton->setText("Try Next Level");

    if(first_game == false){
        //生成方块
        Cubes = new Cube[(mapheight + 2)*(mapwidth + 2)];//加上周围一圈辅助方块
        Map_Cubes = new Cube*[cubenum];//该数组储存指向每一个地图方块的指针
        for(int i = 1; i <= mapheight; i++){
            for(int j = 1; j <= mapwidth; j++){
                Cubes[i * (mapwidth+2) + j].set_assistant(false);//设置地图方块
                Map_Cubes[(i-1)*mapwidth+j-1] = &Cubes[i*(mapwidth+2)+j];
            }
        }
        cube_generate();
        //生成道具，设置道具类型与位置
        hint_timer->stop();
        hinttimerLabel->hide();
        freeze_timer->stop();
        freeze_reset();
        Adizzy_timer->stop();
        Adizzy_reset();
        Bdizzy_timer->stop();
        Bdizzy_reset();
        Buffs = new Buff[buffnum];
        for(int i = 0; i < buffnum; i++)
            Buffs[i].set_level(level);
        buff_generate();

        characterA.set_x(page_width * (-22) / 50);
        characterA.set_y(page_width * (22) / 50);
        characterB.set_x(page_width * 19 / 50);
        characterB.set_y(page_width * 22 / 50);
    }

    gradeA = 0;
    gradeALabel->setText("Grade\n" + formatGrade(gradeA));
    gradeB = 0;
    if(gamemode == 0) gradeBLabel->setText("");
    else gradeBLabel->setText("Grade\n" + formatGrade(gradeB));//清零游戏状态

    switch(level){
    case 0:
        timeLeft = timeLeft_easymode;break;
    case 1:
        timeLeft = timeLeft_hardmode;break;
    case 2:
        timeLeft = timeLeft_chaosmode;break;
    default:
        timeLeft = timeLeft_easymode;break;
    }//重置时间

    game_running = true;
    game_paused = false;
    game_time_over = false;
    timerLabel->setText(formatTime(timeLeft));
    stateLabel->setText("");
    startButton->setEnabled(false); // 禁用按钮
    game_timer->start(1000); // 每秒触发一次
    pauseButton->setEnabled(true); // 启用暂停按钮
}
void RandomMap::updateTimer() {
    if(game_running == false && game_paused == false) {
        startButton->setEnabled(true); // 重新启用按钮
        return;
    }
    if (timeLeft > 0) {
        timeLeft--; // 减少剩余时间
        timerLabel->setText(formatTime(timeLeft)); // 更新显示
        update();
    }else{
        game_timer->stop(); // 停止定时器
        timerLabel->setText("00:00"); // 显示结束信息
        game_running = false;
        game_time_over = true;
        startButton->setEnabled(true); // 重新启用按钮
        first_game = false;

        update();
    }
}
void RandomMap::togglePause() {
    if (game_running) {
        // 如果游戏正在运行，则暂停
        game_running = false; // 停止游戏状态
        game_paused = true;
        game_timer->stop(); // 停止定时器
        pauseButton->setText("Resume"); // 修改按钮文本为 Resume
    } else {
        // 如果游戏已经暂停，则继续
        game_running = true; // 恢复游戏状态
        game_paused = false;
        game_timer->start(1000); // 重新启动定时器
        pauseButton->setText("Pause"); // 修改按钮文本为 Pause
    }
}
int extra_time = 0;
void RandomMap::buff_more_time(){
    switch(level){
    case 0: extra_time = extra_time_easymode; break;
    case 1: extra_time = extra_time_hardmode; break;
    case 2: extra_time = extra_time_chaosmode; break;
    default:break;
    }
    timeLeft += extra_time;
}

void RandomMap::buff_shuffle(){

    std::vector<int> CubesLeftCategory;
    for(int i = 0; i < cubenum; i++){
        if(Map_Cubes[i]->get_cleared() == true) continue;//跳过已经被消除的方块
        CubesLeftCategory.push_back(Map_Cubes[i]->get_category());
        Map_Cubes[i]->set_cleared(true);
        Map_Cubes[i]->set_target(false);
    }
    while(!CubesLeftCategory.empty()){
        int newpoint;
        do{
            newpoint = rand()%cubenum;
        }while(Map_Cubes[newpoint]->get_cleared() == false);

        Map_Cubes[newpoint]->set_category(CubesLeftCategory.back());
        Map_Cubes[newpoint]->set_cleared(false);
        CubesLeftCategory.pop_back();
    }
    characterA.set_x(page_width * (-20) / 50);
    characterA.set_y(page_width * (20) / 50);
    characterB.set_x(page_width * 20 / 50);
    characterB.set_y(page_width * 20 / 50);
}

void RandomMap::buff_hint_start(){
    switch(level){
    case 0: hinttimeLeft = hint_time_easymode;break;
    case 1: hinttimeLeft = hint_time_hardmode;break;
    case 2: hinttimeLeft = hint_time_chaosmode;break;
    default: break;
    }

    hinttimerLabel->setText(formatTime(hinttimeLeft));
    hinttimerLabel->show();
    hint_timer -> start(1000);
}

void RandomMap::updatehint(){
    if(hinttimeLeft > 0 && game_over == false){
        if(game_paused == false)
            hinttimeLeft--;
        hinttimerLabel->setText(formatTime(hinttimeLeft));
        update();

        std::vector<int> hintCubesnumber;
        for(int i = 0; i < cubenum; i++){
            if(Map_Cubes[i]->get_cleared() == true) continue;
            if(Map_Cubes[i]->get_hint() == true && Map_Cubes[i]->get_cleared() == false)
                hintCubesnumber.push_back(i);
        }
        if(hintCubesnumber.size() == 2){
            int CubeAnumber_in_Cubes = (hintCubesnumber[0] / mapwidth + 1) * (mapwidth + 2)  +
                                       hintCubesnumber[0] % mapwidth + 1;
            int CubeBnumber_in_Cubes = (hintCubesnumber[1] / mapwidth + 1) * (mapwidth + 2)  +
                                       hintCubesnumber[1] % mapwidth + 1;
            std::vector<int> points;
            if(match(CubeAnumber_in_Cubes, CubeBnumber_in_Cubes, &points) == true)
                return;
        }
        for(int i = 0; i < hintCubesnumber.size(); i++){
            Map_Cubes[hintCubesnumber[i]]->set_hint(false);
        }
        for(int i = 0; i < cubenum; i++){
            Map_Cubes[i]->set_hint(false);
        }

        for(int i = 0; i < cubenum - 1; i++){
            if(Map_Cubes[i]->get_cleared() == true) continue;

            int CubeAnumber_in_Cubes = (i / mapwidth + 1) * (mapwidth + 2)  + i % mapwidth + 1;
            if(cube_could_be_choosen(CubeAnumber_in_Cubes) == false) continue;

            for(int j = i +1; j < cubenum; j++){
                if(Map_Cubes[j]->get_cleared() == true) continue;
                std::vector<int> points;

                int CubeBnumber_in_Cubes = (j / mapwidth + 1) * (mapwidth + 2)  + j % mapwidth + 1;
                if(cube_could_be_choosen(CubeBnumber_in_Cubes) == false) continue;

                if(match(CubeAnumber_in_Cubes,CubeBnumber_in_Cubes, &points) == true){
                    Map_Cubes[i]->set_hint(true);
                    Map_Cubes[j]->set_hint(true);
                    return;
                }
            }
        }
    }else{
        hinttimerLabel->hide();
        hint_timer->stop();
        for(int i = 0; i < cubenum; i++){
            if(Map_Cubes[i]->get_cleared() == true) continue;
            Map_Cubes[i]->set_hint(false);
        }//令所有方块回归未被提示状态
        hinttimerLabel->setText("");

        update();
    }
}

void RandomMap::buff_freeze_start(int using_character){
    if(using_character == 0){//A在使用
        freeze_timer->stop();
        characterB.set_frozen(true);
        freeze_timer->start(10);
    }else{//B在使用
        freeze_timer->stop();
        characterA.set_frozen(true);
        freeze_timer->start(10);
    }
}
void RandomMap::buff_dizzy_start(int using_character){
    if(using_character == 0){//A在使用
        Bdizzy_timer->stop();
        characterB.set_dizzy(true);
        Bdizzy_timer->start(10);
    }else{//B在使用
        Adizzy_timer->stop();
        characterA.set_dizzy(true);
        Adizzy_timer->start(10);
    }
}
int freezeTime =500;
void RandomMap::updatefreeze(){
    if(game_paused) return;
    if(freezeTime > 0){
        freezeTime--;
    }else{
        freeze_timer -> stop();
        characterA.set_frozen(false);
        characterB.set_frozen(false);
        freezeTime = 500;
    }
}
int AdizzyTime = 700;
int BdizzyTime = 700;
void RandomMap::updateAdizzy(){
    if(game_paused) return;
    if(AdizzyTime > 0){
        AdizzyTime--;
    }else{
        Adizzy_timer -> stop();
        characterA.set_dizzy(false);
        AdizzyTime = 700;
    }
}
void RandomMap::updateBdizzy(){
    if(game_paused) return;
    if(BdizzyTime > 0){
        BdizzyTime--;
    }else{
        Bdizzy_timer -> stop();
        characterB.set_dizzy(false);
        BdizzyTime = 700;
    }
}
void RandomMap::freeze_reset(){
    freeze_timer->stop();
    if(characterA.get_frozen() == true) characterA.set_frozen(false);
    if(characterB.get_frozen() == true) characterB.set_frozen(false);
}
void RandomMap::Adizzy_reset(){
    Adizzy_timer->stop();
    characterA.set_dizzy(false);
}
void RandomMap::Bdizzy_reset(){
    Bdizzy_timer->stop();
    characterB.set_dizzy(false);
}
void RandomMap::touch_buff(Character &character, int characternumber){
    //if(Cubes == nullptr || Map_Cubes == nullptr || Buffs == nullptr) return;
    double x_cha = character.get_x();
    double y_cha = character.get_y();
    double r_cha = character.get_R();

    int enabled = characternumber + 1;//1:玩家A 2:玩家B

    double x_buff;
    double y_buff;
    double size_buff;
    int i = 0;
    while(i < buffnum){
        if(Buffs[i].get_dismissed() == true) {
            i++;
            continue;
        }else{
            size_buff = Buffs[i].get_size();
            x_buff = Buffs[i].get_x() + size_buff;//道具中心横坐标
            y_buff = Buffs[i].get_y() + size_buff;//道具中心纵坐标

            double d_square = (x_cha - x_buff)*(x_cha - x_buff) + (y_cha - y_buff)*(y_cha - y_buff);
            double standard_d_square = (size_buff + r_cha)*(size_buff + r_cha);

            if(d_square <= standard_d_square * 0.7){
                Buffs[i].set_enabled(enabled);//改变该buff选定状态
                character.movingdirection_switch();//人物运动反向
                break;//一轮循环中出现改变选定状态的buff，其他cube可以跳过判定
            }
            i++;
        }
    }
}

void RandomMap::use_buff(){
    //if(Cubes == nullptr || Map_Cubes == nullptr || Buffs == nullptr) return;
    for(int i = 0; i < buffnum; i++){
        if(Buffs[i].get_dismissed() == true) continue;
        if(Buffs[i].get_enabled() == 0) continue;

        int using_character = Buffs[i].get_enabled() - 1;//0:玩家A 1:玩家B

        switch(Buffs[i].get_category()){
        case 0: buff_more_time(); break;
        case 1: buff_shuffle(); break;
        case 2: buff_hint_start(); break;
        case 3: buff_freeze_start(using_character); break;
        case 4: buff_dizzy_start(using_character); break;
        default:break;
        }
        Buffs[i].set_enabled(0);
        Buffs[i].set_dismissed(true);
    }
}

void RandomMap::keyPressEvent(QKeyEvent *event){
    switch(event -> key()){
    case Qt::Key_W:
        if(game_running && !characterA.get_frozen()){
            if(characterA.get_dizzy()) characterA.set_movingdirection(3);
            else characterA.set_movingdirection(1);
        }
        break;
    case Qt::Key_A:
        if(game_running && !characterA.get_frozen()){
            if(characterA.get_dizzy()) characterA.set_movingdirection(4);
            else characterA.set_movingdirection(2);
        }
        break;
    case Qt::Key_S:
        if(game_running && !characterA.get_frozen()){
            if(characterA.get_dizzy()) characterA.set_movingdirection(1);
            else characterA.set_movingdirection(3);
        }
        break;
    case Qt::Key_D:
        if(game_running && !characterA.get_frozen()){
            if(characterA.get_dizzy()) characterA.set_movingdirection(2);
            else characterA.set_movingdirection(4);
        }
        break;
    case Qt::Key_U:
        if(game_running && !characterB.get_frozen()){
            if(characterB.get_dizzy()) characterB.set_movingdirection(3);
            else characterB.set_movingdirection(1);
        }
        break;
    case Qt::Key_H:
        if(game_running && !characterB.get_frozen()){
            if(characterB.get_dizzy()) characterB.set_movingdirection(4);
            else characterB.set_movingdirection(2);
        }
        break;
    case Qt::Key_J:
        if(game_running && !characterB.get_frozen()){
            if(characterB.get_dizzy()) characterB.set_movingdirection(1);
            else characterB.set_movingdirection(3);
        }
        break;
    case Qt::Key_K:
        if(game_running && !characterB.get_frozen()){
            if(characterB.get_dizzy()) characterB.set_movingdirection(2);
            else characterB.set_movingdirection(4);
        }
        break;
    default:
        break;
    }
}

void RandomMap::level_transform(){
    game_over = false;
    Awin = false;
    Bwin = false;

    game_running = false;
    game_time_over = false;
    first_game = true;
    game_paused = false;
    gradeA = 0;
    gradeALabel->setText(formatGrade(gradeA));
    gradeB = 0;
    if(gamemode == 0) gradeBLabel->setText("");
    else gradeBLabel->setText(formatGrade(gradeB));
    level = (level + 1) % 3;

    if(before_start == true){
        switch(level){
        case 0: chooselevelButton->setText("Easy Mode");break;
        case 1: chooselevelButton->setText("Hard Mode");break;
        case 2: chooselevelButton->setText("Chaos Mode");break;
        default: break;
        }
    }else{
        chooselevelButton->setText("Try Next Level");
    }
    characterA.set_x(page_width * (-22) / 50);
    characterA.set_y(page_width * (22) / 50);//清零当前游戏状态
    characterB.set_x(page_width * 22 / 50);
    characterB.set_y(page_width * 22 / 50);
    characterA.set_level(level);
    characterB.set_level(level);

    delete [] Cubes;
    delete [] Map_Cubes;
    delete [] Buffs;


    switch(level){
    case 0:
        mapheight = mapheight_easymode;
        mapwidth = mapwidth_easymode;
        cubenum = cubenum_easymode;
        cube_categories = cube_cates_easymode;
        characterA.set_movingspeed(movingspeed_basic_easymode*page_width / 800.0,
                                   movingspeed_basic_easymode*page_height / 800.0);
        characterB.set_movingspeed(movingspeed_basic_easymode*page_width / 800.0,
                                   movingspeed_basic_easymode*page_height / 800.0);
        timeLeft = timeLeft_easymode;
        timerLabel -> setText(timeLeft_shown_easymode);
        buffnum = buffnum_easymode;
        bonus_basic = bonus_basic_easymode;
        break;
    case 1:
        mapheight = mapheight_hardmode;
        mapwidth = mapwidth_hardmode;
        cubenum = cubenum_hardmode;
        cube_categories = cube_cates_hardmode;
        characterA.set_movingspeed(movingspeed_basic_hardmode*page_width / 800.0,
                                   movingspeed_basic_hardmode*page_height / 800.0);
        characterB.set_movingspeed(movingspeed_basic_hardmode*page_width / 800.0,
                                   movingspeed_basic_hardmode*page_height / 800.0);
        timeLeft = timeLeft_hardmode;
        timerLabel -> setText(timeLeft_shown_hardmode);
        buffnum = buffnum_hardmode;
        bonus_basic = bonus_basic_hardmode;
        break;
    case 2:
        mapheight = mapheight_chaosmode;
        mapwidth = mapwidth_chaosmode;
        cubenum = cubenum_chaosmode;
        cube_categories = cube_cates_chaosmode;
        characterA.set_movingspeed(movingspeed_basic_chaosmode*page_width / 800.0,
                                   movingspeed_basic_chaosmode*page_height / 800.0);
        characterB.set_movingspeed(movingspeed_basic_chaosmode*page_width / 800.0,
                                   movingspeed_basic_chaosmode*page_height / 800.0);
        timeLeft = timeLeft_chaosmode;
        timerLabel -> setText(timeLeft_shown_chaosmode);
        buffnum = buffnum_chaosmode;
        bonus_basic = bonus_basic_chaosmode;
        break;
    default:
        break;
    }
    Cubes = new Cube[(mapheight + 2)*(mapwidth + 2)];//加上周围一圈辅助方块
    Map_Cubes = new Cube*[cubenum];//该数组储存指向每一个地图方块的指针
    for(int i = 1; i <= mapheight; i++){
        for(int j = 1; j <= mapwidth; j++){
            Cubes[i * (mapwidth+2) + j].set_assistant(false);//设置地图方块
            Map_Cubes[(i-1)*mapwidth+j-1] = &Cubes[i*(mapwidth+2)+j];
        }
    }
    cube_generate();

    game_timer->stop(); // 停止定时器
    startButton->setEnabled(true); // 重新启用按钮

    Buffs = new Buff[buffnum];
    for(int i = 0; i < buffnum; i++){
        Buffs[i].set_level(level);
    }
    buff_generate();
    update();

    stateLabel->setText("");
    startButton->setText("Start");
}

void RandomMap::mode_transform(){
    game_over = false;
    Awin = false;
    Bwin = false;
    game_running = false;
    game_time_over = false;
    gradeA = 0;
    gradeB = 0;
    first_game = true;
    game_paused = false;
    switch(level){
    case 0: timeLeft = timeLeft_easymode;break;
    case 1: timeLeft = timeLeft_hardmode;break;
    case 2: timeLeft = timeLeft_chaosmode;break;
    default:break;
    }

    gradeALabel->setText(formatGrade(gradeA));//清零当前游戏状态

    game_timer->stop(); // 停止定时器
    timerLabel->setText(formatTime(timeLeft));
    startButton->setEnabled(true); // 重新启用按钮

    characterA.set_x(page_width * (-22) / 50);
    characterA.set_y(page_height * (22) / 50);

    if(gamemode == 0){
        gamemode = 1;//转到双人模式
        choosemodeButton->setText("Play Myself");
        characterB.set_x(page_width * 22 / 50);
        characterB.set_y(page_height * 22 / 50);

        gradeBLabel->setText(formatGrade(gradeB));
    }else{
        gamemode = 0;//转到单人模式
        choosemodeButton->setText("Play with friend");
    }
    if(before_start == true){
        switch(gamemode){
        case 0: choosemodeButton->setText("Single Mode");break;
        case 1: choosemodeButton->setText("Battle Mode");break;
        default: break;
        }
    }

    delete [] Cubes;
    delete [] Map_Cubes;
    delete [] Buffs;
    Cubes = new Cube[(mapheight + 2)*(mapwidth + 2)];//加上周围一圈辅助方块
    Map_Cubes = new Cube*[cubenum];//该数组储存指向每一个地图方块的指针
    for(int i = 1; i <= mapheight; i++){
        for(int j = 1; j <= mapwidth; j++){
            Cubes[i * (mapwidth+2) + j].set_assistant(false);//设置地图方块
            Map_Cubes[(i-1)*mapwidth+j-1] = &Cubes[i*(mapwidth+2)+j];
        }
    }
    cube_generate();
    game_timer->stop(); // 停止定时器
    startButton->setEnabled(true); // 重新启用按钮

    Buffs = new Buff[buffnum];
    for(int i = 0; i < buffnum; i++){
        Buffs[i].set_level(level);
    }
    buff_generate();
    update();

    stateLabel->setText("");
    startButton->setText("Start");
}

void RandomMap::choose_cube(Character &character, int characternumber){
    //if(Cubes == nullptr || Map_Cubes == nullptr || Buffs == nullptr) return;
    double x_cha = character.get_x();
    double y_cha = character.get_y();
    double r_cha = character.get_R();

    int i = 0;
    double x_cube;
    double y_cube;
    double size_cube;

    while(i < cubenum){
        if(Map_Cubes[i] -> get_cleared() == true) {
            i++;
            continue;
        }//判断选定cube时跳过已被消除的cube
        else{
            size_cube = Map_Cubes[i] -> get_size();
            x_cube = Map_Cubes[i] -> get_x() + size_cube;//方块中心横坐标
            y_cube = Map_Cubes[i] -> get_y() + size_cube;//方块中心纵坐标


            if((x_cha >= x_cube - size_cube) && (x_cha <= x_cube + size_cube) && (y_cha >= y_cube)){
                if(character.get_movingdirection() == 1){
                    if(y_cha - y_cube <= size_cube + r_cha){
                        if(characternumber == 0)
                            Map_Cubes[i] -> target_by_A_switch();//改变该cube选定状态
                        else Map_Cubes[i] -> target_by_B_switch();//改变该cube选定状态
                        character.movingdirection_switch();//人物运动反向
                        break;//一轮循环中出现改变选定状态的cube，其他cube可以跳过判定
                    }
                }
            }else if((y_cha <= y_cube + size_cube) && (y_cha >= y_cube - size_cube) && (x_cha >= x_cube)){
                if(character.get_movingdirection() == 2){
                    if(x_cha - x_cube <= size_cube + r_cha){
                        if(characternumber == 0)
                            Map_Cubes[i] -> target_by_A_switch();//改变该cube选定状态
                        else Map_Cubes[i] -> target_by_B_switch();//改变该cube选定状态
                        character.movingdirection_switch();
                        break;
                    }
                }
            }else if((x_cha >= x_cube - size_cube) && (x_cha <= x_cube + size_cube) && (y_cha <= y_cube)){
                if(character.get_movingdirection() == 3){
                    if(y_cube - y_cha <= size_cube + r_cha){
                        if(characternumber == 0)
                            Map_Cubes[i] -> target_by_A_switch();//改变该cube选定状态
                        else Map_Cubes[i] -> target_by_B_switch();//改变该cube选定状态
                        character.movingdirection_switch();
                        break;
                    }
                }
            }else if((y_cha <= y_cube + size_cube) && (y_cha >= y_cube - size_cube) && (x_cha <= x_cube)){
                if(character.get_movingdirection() == 4){
                    if(x_cube - x_cha <= size_cube + r_cha){
                        if(characternumber == 0)
                            Map_Cubes[i] -> target_by_A_switch();//改变该cube选定状态
                        else Map_Cubes[i] -> target_by_B_switch();//改变该cube选定状态
                        character.movingdirection_switch();
                        break;
                    }
                }
            }else{
                double d1 = sqrt((x_cha - (x_cube - size_cube))*(x_cha - (x_cube - size_cube)) +
                                 (y_cha - (y_cube - size_cube))*(y_cha - (y_cube - size_cube)))- r_cha;
                double d2 = sqrt((x_cha - (x_cube + size_cube))*(x_cha - (x_cube + size_cube)) +
                                 (y_cha - (y_cube - size_cube))*(y_cha - (y_cube - size_cube)))- r_cha;
                double d3 = sqrt((x_cha - (x_cube - size_cube))*(x_cha - (x_cube - size_cube)) +
                                 (y_cha - (y_cube + size_cube))*(y_cha - (y_cube + size_cube)))- r_cha;
                double d4 = sqrt((x_cha - (x_cube + size_cube))*(x_cha - (x_cube + size_cube)) +
                                 (y_cha - (y_cube + size_cube))*(y_cha - (y_cube + size_cube)))- r_cha;

                if(d1 <= 0 || d2 <= 0 || d3 <=0 || d4 <=0){
                    character.movingdirection_switch();
                }
            }
            i++;
        }
    }
    update();
}

bool RandomMap::match_cube(){//匹配被选中的两个方块
    Cube *MatchCube_A = nullptr;
    Cube *MatchCube_B = nullptr;
    int CubeAnumber_in_Cubes;
    int CubeBnumber_in_Cubes;
    bool match_by_A = false;
    bool match_by_B = false;

    for(int i = 0; i < cubenum; i++){
        if(Map_Cubes[i] -> get_cleared() == false && Map_Cubes[i] -> get_target_by_A() == true){
            if(MatchCube_A == nullptr){
                MatchCube_A = Map_Cubes[i];
                CubeAnumber_in_Cubes = (i / mapwidth + 1) * (mapwidth + 2)  + i % mapwidth + 1;
            }
            else if(MatchCube_B == nullptr){
                MatchCube_B = Map_Cubes[i];//此时至少有两个cube被选中
                CubeBnumber_in_Cubes = (i / mapwidth + 1) * (mapwidth + 2)  + i % mapwidth + 1;
                break;
            }
        }
    }
    if(MatchCube_B == nullptr) match_by_A = false;//只有一个cube被选中
    else{
        MatchCube_A -> set_target_by_A(false);
        MatchCube_B -> set_target_by_A(false);
        std::vector<int> points;
        if(match(CubeAnumber_in_Cubes, CubeBnumber_in_Cubes, &points) == true){
            //两个方块类别相同且可以通过两次及以内的折线连接
            Path newpath;
            newpath.set_points(points);
            newpath.set_characterNumber(0);
            Paths.push_back(newpath);

            MatchCube_A -> set_cleared(true);
            MatchCube_B -> set_cleared(true);

            Cubes_Just_Cleared.push_back(Cubes[CubeAnumber_in_Cubes]);
            Cubes_Just_Cleared.push_back(Cubes[CubeBnumber_in_Cubes]);

            gradeA += grade_increase;
            gradeALabel->setText("Grade\n" + formatGrade(gradeA));

            match_by_A = true;
        }else match_by_A = false;
    }

    MatchCube_A = nullptr;
    MatchCube_B = nullptr;
    CubeAnumber_in_Cubes = -1;
    CubeBnumber_in_Cubes = -1;//清零因判断玩家A操作而改变的变量状态

    if(gamemode == 0) return match_by_A;//单人模式下跳过对玩家B的判断

    for(int i = 0; i < cubenum; i++){
        if(Map_Cubes[i] -> get_cleared() == false && Map_Cubes[i] -> get_target_by_B() == true){
            if(MatchCube_A == nullptr){
                MatchCube_A = Map_Cubes[i];
                CubeAnumber_in_Cubes = (i / mapwidth + 1) * (mapwidth + 2)  + i % mapwidth + 1;
            }
            else if(MatchCube_B == nullptr){
                MatchCube_B = Map_Cubes[i];//此时至少有两个cube被选中
                CubeBnumber_in_Cubes = (i / mapwidth + 1) * (mapwidth + 2)  + i % mapwidth + 1;
                break;
            }
        }
    }
    if(MatchCube_B == nullptr) match_by_B = false;//只有一个cube被选中
    else{
        MatchCube_A -> set_target_by_B(false);
        MatchCube_B -> set_target_by_B(false);
        std::vector<int> points;
        if(match(CubeAnumber_in_Cubes, CubeBnumber_in_Cubes, &points) == true){
            //两个方块类别相同且可以通过两次及以内的折线连接
            Path newpath;
            newpath.set_points(points);
            newpath.set_characterNumber(1);
            Paths.push_back(newpath);

            MatchCube_A -> set_cleared(true);
            MatchCube_B -> set_cleared(true);

            Cubes_Just_Cleared.push_back(Cubes[CubeAnumber_in_Cubes]);
            Cubes_Just_Cleared.push_back(Cubes[CubeBnumber_in_Cubes]);

            gradeB += grade_increase;
            gradeBLabel->setText("Grade\n" + formatGrade(gradeB));

            match_by_B = true;
        }else match_by_B = false;
    }

    if(match_by_A == false && match_by_B == false) return false;
    else return true;
}

bool RandomMap::match(int CubeAnumber_in_Cubes, int CubeBnumber_in_Cubes, std::vector<int> *points) {
    if (CubeAnumber_in_Cubes >= (mapwidth + 2) * (mapheight + 2) || CubeAnumber_in_Cubes < 0 ||
        CubeBnumber_in_Cubes >= (mapwidth + 2) * (mapheight + 2) || CubeBnumber_in_Cubes < 0 ||
        CubeAnumber_in_Cubes == CubeBnumber_in_Cubes)
        return false;

    if (Cubes[CubeAnumber_in_Cubes].get_category() != Cubes[CubeBnumber_in_Cubes].get_category())
        return false; //方块类别不同直接退出

    std::vector<int> path; //用于暂时存储路径
    std::vector<int> best_path; //记录最优路径
    int min_length = INT_MAX; //初始化最小路径长度为最大值
    bool found = false;

    //使用DFS（深度优先搜索）进行搜索
    std::function<void(int, int, int)> dfs = [&](int current, int direction, int turns) {
        //found==true时不返回，而是遍历寻找所有可能路径并比较
        if (turns > 2) return; //超出转折限制

        path.push_back(current); //记录当前方块到临时路径中

        if (current == CubeBnumber_in_Cubes) { //到达目标
            found = true;
            if (path.size() < min_length) { //如果找到的路径更短
                min_length = path.size();
                best_path = path; //更新最优路径
            }
            path.pop_back();
            return; // 返回
        }

        //递归探索四个方向所有可能的路径
        for (int i = 0; i < 4; ++i) {
            if (direction != -1 && (i - direction == 2 || i - direction == -2)) continue; //避免出现掉头情况

            int next;
            if (i == 0) next = upper_cube(current);
            else if (i == 1) next = left_cube(current);
            else if (i == 2) next = down_cube(current);
            else next = right_cube(current);

            if (next != -1 && (next == CubeBnumber_in_Cubes ||
                               Cubes[next].get_assistant() == true || Cubes[next].get_cleared() == true)) {
                //该方向相邻处存在可经过的方块
                int new_turns = (direction != i && direction != -1) ? turns + 1 : turns;
                dfs(next, i, new_turns);
            }
        }
        path.pop_back(); //在回溯时移除当前节点
    };

    //开始从CubeA进行DFS
    dfs(CubeAnumber_in_Cubes, -1, 0);

    //判断是否找到合法路径
    if (found && !best_path.empty()) {
        *points = best_path; //复制路径信息（途径的每个格子的编号）到points
        return true; //找到合法路径
    }

    points->clear();
    return false; //未找到合法路径
}

bool RandomMap::solvable(){
    bool all_cleared = true;
    for(int i = 1; i <= mapheight; i++){
        for(int j = 1; j <= mapwidth; j++){
            if(Cubes[i * (mapwidth + 2) + j].get_cleared() == true) continue;
            all_cleared = false;
            for(int k = 0; k < cubenum; k++){
                if(Map_Cubes[k]->get_cleared() == true) continue;
                int CubeA = i * (mapwidth + 2) + j;
                int CubeB = (k/mapwidth + 1) * (mapwidth + 2) + k%mapwidth + 1;
                std::vector<int> points;
                if(match(CubeA, CubeB, &points) == true)
                    return true;
            }
        }
    }
    if(all_cleared == true) return true;
    else return false;
}

void RandomMap::check_game_state(){
    //判断游戏是否胜利（清除全部方块）

    bool win = true;
    for(int i = 0; i < cubenum; i++){
        if(Map_Cubes[i]->get_cleared() == false){
            win = false;
            break;
        }
    }
    bool unsolv_fail = false;
    if (solvable() == false){
        unsolv_fail = true;
        for (int i = 0; i < Buffs->get_size(); i++){
            if (Buffs[i].get_dismissed() == false && Buffs[i].get_category() == 1){ // 存在未使用的shuffle道具
                unsolv_fail = false;
                break;
            }
        }
    }
    if(gamemode == 0){//单人模式
        if(win == true) {//游戏胜利（所有方块均被消除）
            game_over = true;
            Awin = true;
            stateLabel->setText("You Win");
            int buff_bonus = 0;
            int time_bonus = 0;
            int time_basic = extra_time_easymode;
            switch(level){
            case 0: time_basic = extra_time_easymode; break;
            case 1: time_basic = extra_time_hardmode; break;
            case 2: time_basic = extra_time_chaosmode; break;
            default:break;
            }
            for(int i = 0; i < buffnum; i++){
                if(Buffs[i].get_dismissed() == false){
                    buff_bonus += 0.7 * time_basic * bonus_basic;
                }
            }
            if(timeLeft >= 1){
                time_bonus += timeLeft * bonus_basic;
            }
            int finalgrade = gradeA + time_bonus + buff_bonus;
            int bonusgrade = finalgrade - gradeA;
            QString gradelevel = "TRY HARDER!\nOr just go to bed \nand sleep.";
            switch(level){
            case 0:
                //为增进游戏体验对bonus进行调整
                buff_bonus *= 5;
                time_bonus *= 5;
                finalgrade = gradeA + time_bonus + buff_bonus;
                bonusgrade = finalgrade - gradeA;
                if(bonusgrade >= 1500) gradelevel = "LEGEND!\nI can't believe my eyes...";
                else if(bonusgrade >= 1300) gradelevel = "PERFECT!\nOlympics need you!";
                else if(bonusgrade >= 1100) gradelevel = "GREAT!\nHow did you do that?";
                else if(bonusgrade >= 900) gradelevel = "NICE!\nYou are skilled.";
                break;
            case 1:
                if(bonusgrade >= 8000) gradelevel = "LEGEND!\nI can't believe my eyes...";
                else if(bonusgrade >= 7500) gradelevel = "PERFECT!\nOlympics need you!";
                else if(bonusgrade >= 6000) gradelevel = "GREAT!\nHow did you do that?";
                else if(bonusgrade >= 4500) gradelevel = "NICE!\nYou are skilled.";
                break;
            case 2:
                //为增进游戏体验对bonus进行调整
                buff_bonus /= 5;
                time_bonus /= 5;
                finalgrade = gradeA + time_bonus + buff_bonus;
                bonusgrade = finalgrade - gradeA;
                if(bonusgrade >= 9000) gradelevel = "LEGEND!\nI can't believe my eyes...";
                else if(bonusgrade >= 7800) gradelevel = "PERFECT!\nOlympics need you!";
                else if(bonusgrade >= 6200) gradelevel = "GREAT!\nHow did you do that?";
                else if(bonusgrade >= 5600) gradelevel = "NICE!\nYou are skilled.";
                break;
            default:break;
            }

            gradeALabel->setText("Grade\n" + formatGrade(finalgrade));
            QString win_info(gradelevel +"\nTimeBonus: " + QString::number(time_bonus) +
                             "\nBuffBonus: " + QString::number(buff_bonus));
            stateLabel->setText(win_info);
            game_running = false;
            startButton->setEnabled(true);
            first_game = false;
        }
        if(unsolv_fail == true) {//地图无解
            game_over = true;
            Awin = false;
            stateLabel->setText("Map Unsolvable. \nYou Failed. \nWell...You'll get more experience.");
            game_running = false;
            first_game = false;
        }
        if(game_time_over == true){//倒计时结束，游戏失败
            game_over = true;
            Awin = false;
            stateLabel->setText("Time Over. You Failed. \nHonestly, \nJust go to bed and sleep.");
            game_running = false;
            first_game = false;
        }
    }else{
        //双人模式
        if(win == true || unsolv_fail == true || game_time_over == true){
            game_over = true;
            if(gradeA > gradeB){
                QString win_info("A Win.\n \n    Good job!                "
                                 "Maybe\n                              next time...");
                stateLabel->setText(win_info);
                Awin = true;
                Bwin = false;
            }else if(gradeB > gradeA){
                QString win_info("B Win.\n \n Maybe                      Good job!\n next time...");
                stateLabel->setText(win_info);
                Awin = false;
                Bwin = true;
            }else{//平手
                QString win_info("What a coincidence!\nYou both win.");
                stateLabel->setText(win_info);
                Awin = true;
                Bwin = true;
            }
            game_running = false;
            startButton->setEnabled(true);
            first_game = false;
        }
    }
}

int time_flag = 0;

void RandomMap::paintEvent(QPaintEvent *){


    int side = qMin(this -> width(), this -> height());

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(width() / 2, height() / 2);
    painter.scale(side / page_width, side / page_height);
    painter.setPen(Qt::NoPen);

    //加载背景图片
    QPixmap backgroundpixmap(":/pictures/picture/background.jpg"); // 替换为实际图片路径

    QRectF target(-400,-400,800,800);
    QRectF source(0.0, 0.0, backgroundpixmap.width(),backgroundpixmap.width());

    painter.drawPixmap(target,backgroundpixmap,source);


    //随机给方块涂色
    if(Cubes != nullptr){
        for(int i = 0; i < (mapwidth + 2)*(mapheight + 2); i++){
            Cubes[i].set_level(level);
        }//为所有方块设置等级（即大小）
        //画出方块（含被提示的方块对）
        QColor hintCubeColor(255,255,255,255);
        for(int i = 0; i < cubenum; i++){
            if(Map_Cubes[i] -> get_cleared() == true) continue;

            QPixmap picture = Map_Cubes[i] -> get_picture();
            QRectF target(Map_Cubes[i] -> get_x(), Map_Cubes[i] ->  get_y(), Map_Cubes[i] -> get_size() * 2, Map_Cubes[i] -> get_size() *2);
            QRectF source(0.0, 0.0, picture.width(),picture.width());

            painter.drawPixmap(target,picture,source);

            if(Map_Cubes[i] -> get_hint() == true){
                painter.setBrush(hintCubeColor);
                painter.drawRect(Map_Cubes[i] -> get_x(), Map_Cubes[i] ->  get_y(), Map_Cubes[i] -> get_size() * 2, Map_Cubes[i] -> get_size() *2);

                QRectF target(Map_Cubes[i] -> get_x() + 0.2 * Map_Cubes[i] -> get_size(),
                              Map_Cubes[i] ->  get_y() + 0.2 * Map_Cubes[i] -> get_size(),
                              (Map_Cubes[i] -> get_size()*0.8) * 2, (Map_Cubes[i] -> get_size()*0.8) *2);
                painter.drawPixmap(target,picture,source);

            }

            if(Map_Cubes[i]->get_target_by_A() == true || Map_Cubes[i]->get_target_by_B() == true){
                painter.setBrush(Map_Cubes[i] -> get_color());
                painter.drawRect(Map_Cubes[i] -> get_x(), Map_Cubes[i] ->  get_y(), Map_Cubes[i] -> get_size() * 2, Map_Cubes[i] -> get_size() *2);
            }

        }
    }

    //画出道具（暂时用方块代替）
    if(Buffs != nullptr){
        for(int i = 0; i < buffnum; i++){
            if(Buffs[i].get_dismissed() == true || Buffs[i].get_enabled() == true)
                continue;

            QPixmap picture = Buffs[i].get_picture();
            QRectF target(Buffs[i].get_x(), Buffs[i].get_y(), Buffs[i].get_size() * 2, Buffs[i].get_size() *2);
            QRectF source(picture.width()*0.1, picture.height()*0.1, picture.width()*0.8,picture.height()*0.8);
            painter.drawPixmap(target,picture,source);

        }
    }

    //画出人物
    QPixmap characterA_picture = characterA.get_picture();
    QRectF characterA_target(characterA.get_x() - characterA.get_R(),
                             characterA.get_y() - characterA.get_R(), characterA.get_R() * 2, characterA.get_R() * 2);
    QRectF characterA_source(characterA_picture.width()*0.1, characterA_picture.height()*0.1,
                             characterA_picture.width()*0.8,characterA_picture.height()*0.8);
    painter.drawPixmap(characterA_target,characterA_picture,characterA_source);

    if(gamemode == 1){//双人模式下需要画出characterB
        QPixmap characterB_picture = characterB.get_picture();
        QRectF characterB_target(characterB.get_x() - characterB.get_R(),
                                 characterB.get_y() - characterB.get_R(), characterB.get_R() * 2, characterB.get_R() * 2);
        QRectF characterB_source(characterB_picture.width()*0.1, characterB_picture.height()*0.1,
                                 characterB_picture.width()*0.8,characterB_picture.height()*0.8);
        painter.drawPixmap(characterB_target,characterB_picture,characterB_source);
    }
    QColor frozenColor;
    frozenColor.setRgb(81,185,234,180);
    painter.setBrush(frozenColor);
    if(gamemode == 1 && characterA.get_frozen() == true){
        painter.drawRect(characterA.get_x() - characterA.get_R()*1.6,
                         characterA.get_y() - characterA.get_R()*1.6, characterA.get_R() * 3.2, characterA.get_R() * 3.2);
    }
    if(gamemode == 1 && characterB.get_frozen() == true){
        painter.drawRect(characterB.get_x() - characterB.get_R()*1.6,
                         characterB.get_y() - characterB.get_R()*1.6, characterB.get_R() * 3.2, characterB.get_R() * 3.2);
    }
    QColor dizzyColor;
    dizzyColor.setRgb(230,221,82,180);
    painter.setBrush(dizzyColor);
    if(gamemode == 1 && characterA.get_dizzy() == true){
        painter.drawEllipse(characterA.get_x() - characterA.get_R()*1.3,
                            characterA.get_y() - characterA.get_R()*1.3, characterA.get_R() * 2.6, characterA.get_R() * 2.6);
    }
    if(gamemode == 1 && characterB.get_dizzy() == true){
        painter.drawEllipse(characterB.get_x() - characterB.get_R()*1.3,
                            characterB.get_y() - characterB.get_R()*1.3, characterB.get_R() * 2.6, characterB.get_R() * 2.6);
    }


    //画出路径与刚被消除的方块
    if(!Paths.empty() && !Cubes_Just_Cleared.empty()){
        if(++time_flag <= 60){
            if(!Cubes_Just_Cleared.empty()){
                for(int i = 0; i < Cubes_Just_Cleared.size(); i++){

                    QPixmap picture = Cubes_Just_Cleared[i].get_picture();

                    QRectF target(Cubes_Just_Cleared[i].get_x(), Cubes_Just_Cleared[i].get_y(),
                                  Cubes_Just_Cleared[i].get_size() * 2, Cubes_Just_Cleared[i].get_size() *2);
                    QRectF source(0.0, 0.0, picture.width(),picture.width());
                    painter.drawPixmap(target,picture,source);
                }
            }
            if(!Paths.empty()){
                int characterNumber = Paths.back().get_characterNumber();
                QColor pathColor = characterA.get_color();
                if(characterNumber == 1)
                    pathColor = characterB.get_color();

                painter.setBrush(pathColor);

                std::vector<int> points = Paths.back().get_points();

                double path_width = Cubes[0].get_size() * 0.2;
                double path_length = Cubes[0].get_size() + path_width;//连接路径上两个相邻方块的一小段

                if(points.size() >= 2){

                    for(int i = 0; i < points.size() - 1; i++){
                        double path_x;//该段path矩形左上端点横坐标
                        double path_y;//该段path矩形左上端点纵坐标

                        if(points[i + 1] - points[i] == -1){//第i+1个方块位于第i个方块相邻的左侧
                            path_x = Cubes[points[i+1]].get_x() + Cubes[points[i+1]].get_size() - path_width;
                            path_y = Cubes[points[i+1]].get_y() + Cubes[points[i+1]].get_size() - path_width;
                            painter.drawRect(path_x, path_y, path_length*2, path_width*2);

                        }else if(points[i + 1] - points[i] == 1){//第i+1个方块位于第i个方块相邻的右侧
                            path_x = Cubes[points[i]].get_x() + Cubes[points[i]].get_size() - path_width;
                            path_y = Cubes[points[i]].get_y() + Cubes[points[i]].get_size() - path_width;
                            painter.drawRect(path_x, path_y, path_length*2, path_width*2);

                        }else if(points[i] - points[i + 1] == mapwidth + 2){//第i+1个方块位于第i个方块相邻的上侧
                            path_x = Cubes[points[i+1]].get_x() + Cubes[points[i+1]].get_size() - path_width;
                            path_y = Cubes[points[i+1]].get_y() + Cubes[points[i+1]].get_size() - path_width;
                            painter.drawRect(path_x, path_y, path_width*2, path_length*2);

                        }else if(points[i + 1] - points[i] == mapwidth + 2){//第i+1个方块位于第i个方块相邻的下侧
                            path_x = Cubes[points[i]].get_x() + Cubes[points[i]].get_size() - path_width;
                            path_y = Cubes[points[i]].get_y() + Cubes[points[i]].get_size() - path_width;
                            painter.drawRect(path_x, path_y, path_width*2, path_length*2);

                        }
                    }
                }
            }
        }else{
            time_flag = 0;
            Paths.clear();
            Cubes_Just_Cleared.clear();
        }
    }else time_flag = 0;

    if(game_running == false && before_start == false){
        QColor game_notrunning_color(0,0,0,150);
        painter.setBrush(game_notrunning_color);
        painter.drawRect(this->width()*(-1),this->height()*(-1),this->width()*2,this->height()*2);

        QPixmap hellolinkgame(":/pictures/picture/hellolinkgame.png");
        QRectF target(180,-400,250,250);
        QRectF source(0,0,hellolinkgame.width(),hellolinkgame.height());
        painter.drawPixmap(target,hellolinkgame,source);

    }else if(before_start == true){//开始菜单页面绘制

        QRectF target(page_width*(-0.5),page_height*(-0.5),page_width,page_height);
        QPixmap backgroundPicture(":/pictures/picture/background2.jpg");
        QRectF source(0,0,backgroundPicture.width(),backgroundPicture.height());
        painter.drawPixmap(target,backgroundPicture,source);

        QPixmap hellolinkgame(":/pictures/picture/hellolinkgame.png");
        target.setRect(-370,-370,600,600);
        source.setRect(0,0,hellolinkgame.width(),hellolinkgame.height());
        painter.drawPixmap(target,hellolinkgame,source);

        target.setRect(280,-200,90,90);
        source.setRect(0, 0, characterA.get_picture().width(), characterA.get_picture().height());
        painter.drawPixmap(target, characterA.get_picture(), source);

        if(gamemode == 1){
            target.setRect(280,-100,90,90);
            source.setRect(0, 0, characterB.get_picture().width(), characterB.get_picture().height());
            painter.drawPixmap(target, characterB.get_picture(), source);
        }
    }
    if(game_paused == false && before_start == false && game_running == false && game_over == true){//游戏结束
        int ACategory = characterA.get_category();
        int BCategory = characterB.get_category();
        QPixmap APicture;
        QPixmap BPicture;
        QRectF target;
        QRectF source(0,0,APicture.width(),APicture.height());
        if(Awin){
            switch(ACategory){
            case 0: APicture.load(":/characters/picture/irasutoya-win.png");break;
            case 1: APicture.load(":/characters/picture/pinkcat-win.png");break;
            case 2: APicture.load(":/characters/picture/blackcat-win.png");break;
            case 3: APicture.load(":/characters/picture/chocoicecream-win.png");break;
            case 4: APicture.load(":/characters/picture/snowman-win.png");break;
            default: APicture.load(":/characters/picture/irasutoya-win.png");break;
            }
        }else{
            switch(ACategory){
            case 0: APicture.load(":/characters/picture/irasutoya-lose.png");break;
            case 1: APicture.load(":/characters/picture/pinkcat-lose.png");break;
            case 2: APicture.load(":/characters/picture/blackcat-lose.png");break;
            case 3: APicture.load(":/characters/picture/chocoicecream-lose.png");break;
            case 4: APicture.load(":/characters/picture/snowman-lose.png");break;
            default: APicture.load(":/characters/picture/irasutoya-lose.png");break;
            }
        }
        if(gamemode == 0){//单人模式
            target.setRect(-180,-180,360,360);
            painter.drawPixmap(target,APicture,source);
        }else{
            if(Bwin){
                switch(BCategory){
                case 0: BPicture.load(":/characters/picture/irasutoya-win.png");break;
                case 1: BPicture.load(":/characters/picture/pinkcat-win.png");break;
                case 2: BPicture.load(":/characters/picture/blackcat-win.png");break;
                case 3: BPicture.load(":/characters/picture/chocoicecream-win.png");break;
                case 4: BPicture.load(":/characters/picture/snowman-win.png");break;
                default: BPicture.load(":/characters/picture/irasutoya-win.png");break;
                }
            }else{
                switch(BCategory){
                case 0: BPicture.load(":/characters/picture/irasutoya-lose.png");break;
                case 1: BPicture.load(":/characters/picture/pinkcat-lose.png");break;
                case 2: BPicture.load(":/characters/picture/blackcat-lose.png");break;
                case 3: BPicture.load(":/characters/picture/chocoicecream-lose.png");break;
                case 4: BPicture.load(":/characters/picture/snowman-lose.png");break;
                default: BPicture.load(":/characters/picture/irasutoya-lose.png");break;
                }
            }
            target.setRect(-350,-150,300,300);
            painter.drawPixmap(target,APicture,source);
            target.setRect(50,-150,300,300);
            source.setRect(0,0,BPicture.width(),BPicture.height());
            painter.drawPixmap(target,BPicture,source);
        }
    }

};
int RandomMap::upper_cube(int current_cube){
    if(current_cube < mapwidth + 2 || current_cube >= (mapwidth + 2)*(mapheight + 2))
        return -1;//若当前方块在第一排或为非法编号，返回-1
    else{
        return current_cube - mapwidth - 2;//若当前方块编号合法且位于其他排，返回上方方块编号
    }
}
int RandomMap::left_cube(int current_cube){
    if(current_cube % (mapwidth + 2) == 0 || current_cube >= (mapwidth + 2)*(mapheight + 2) || current_cube < 0)
        return -1;//若当前方块在第一列或为非法编号，返回-1
    else{
        return current_cube - 1;//若当前方块编号合法且位于其他列，返回左侧方块编号
    }
}
int RandomMap::down_cube(int current_cube){
    if(current_cube > (mapwidth + 2)*(mapheight + 1) - 1 || current_cube < 0)
        return -1;//若当前方块在最后一排或为非法编号，返回-1
    else{
        return current_cube + mapwidth + 2;//若当前方块编号合法且位于其他排，返回下方方块编号
    }
}
int RandomMap::right_cube(int current_cube){
    if(current_cube % (mapwidth + 2) == mapwidth + 1 || current_cube >= (mapwidth + 2)*(mapheight + 2) || current_cube < 0)
        return -1;//若当前方块在最后一列或为非法编号，返回-1
    else{
        return current_cube + 1;//若当前方块编号合法且位于其他列，返回右侧方块编号
    }
}
bool RandomMap::cube_could_be_choosen(int current_cube){

    if(Cubes[current_cube].get_assistant() == true) return false;//为辅助方块
    if(current_cube < 0 || current_cube >= (mapwidth +2)*(mapheight +2)) return false;//编号不合法

    int Upper_Cube = upper_cube(current_cube);
    int Left_Cube = left_cube(current_cube);
    int Down_Cube = down_cube(current_cube);
    int Right_Cube = right_cube(current_cube);
    if(Cubes[Upper_Cube].get_cleared() == true || Cubes[Upper_Cube].get_assistant() == true ||
        Cubes[Left_Cube].get_cleared() == true || Cubes[Left_Cube].get_assistant() == true ||
        Cubes[Down_Cube].get_cleared() == true || Cubes[Down_Cube].get_assistant() == true ||
        Cubes[Right_Cube].get_cleared() == true || Cubes[Right_Cube].get_assistant() == true){

        return true;
    }

    return false;
}
void RandomMap::cube_generate(){
    for(int i = 0; i < (mapwidth + 2)*(mapheight + 2); i++){
        Cubes[i].set_level(level);
    }//为所有方块设置等级（即大小）
    for(int i = 0; i < cubenum; i++){
        if(Map_Cubes[i] -> get_cleared() == true) continue;
        if(Map_Cubes[i] -> matched == false){

            int match_number;
            do{
                match_number = rand() % cubenum;
            }while(match_number <= i || Map_Cubes[match_number] -> matched == true);

            Map_Cubes[i] ->  matched = true;
            Map_Cubes[match_number] -> matched = true;
            //随机生成方块类型（上色）
            int random_cate = rand() % cube_categories;
            Map_Cubes[i] -> set_category(random_cate);
            Map_Cubes[match_number] -> set_category(random_cate);
        }
    }

    //确定方块位置
    for(int i = 0; i < mapheight+2; i++){
        for(int j = 0; j < mapwidth+2; j++){
            int size = Cubes[0].get_size();
            double x = (j - (mapwidth+2)/2) * size * 2;
            double y = (i - (mapheight+2)/2) * size * 2;
            Cubes[i * (mapwidth+2) + j].set_x(x);
            Cubes[i * (mapwidth+2) + j].set_y(y);
        }
    }
}
void RandomMap::buff_generate(){
    if(Cubes == nullptr || Map_Cubes == nullptr || Buffs == nullptr) return;
    //设置buff类型
    int category_cnt = 3;
    if(gamemode == 0){
        for(int i = 0; i < buffnum; i++){
            int category = rand()%category_cnt;
            Buffs[i].set_category(category);
        }
    }else{
        for(int i = 0; i < buffnum; i++){
            int category = rand()%category_cnt;
            switch(category){
                case 0: category = 1; break;
                case 1: category = 3; break;
                case 2: category = 4; break;
                default: category = 1; break;
            }
            Buffs[i].set_category(category);
        }
    }

    double cubesize = size_easymode;
    switch(level){
    case 0: cubesize = size_easymode; break;
    case 1: cubesize = size_hardmode; break;
    case 2: cubesize = size_chaosmode; break;
    default: break;
    }

    double *buffs_x = new double[buffnum];
    double *buffs_y = new double[buffnum];
    for(int i = 0; i < buffnum; i++){
        double x;
        double y;
        int place_helper = rand() % 2;
        bool situation_used = false;
        if(place_helper == 0){
            do{
                situation_used = false;
                x = (rand()%(mapwidth) - (mapwidth)/2 ) * cubesize * 2;
                y = (rand()%2) ? ((0 - mapheight/2 -2) * cubesize * 2) :
                        (((mapheight + 3) - mapheight/2 - 2) * cubesize * 2);
                if(i == 0) break;
                for(int j = 0; j < i; j++){
                    if(buffs_x[j] == x && buffs_y[j] == y){
                        situation_used = true;
                        break;
                    }
                }
            }while(situation_used == true);
        }else{
            do{
                situation_used = false;
                y = (rand()%(mapheight) - mapheight/2 ) * cubesize * 2;
                x = (rand()%2) ? ((0 - mapwidth/2 - 2) * cubesize * 2) :
                        (((mapwidth+3) - mapwidth/2 - 2) * cubesize * 2);
                if(i == 0) break;
                for(int j = 0; j < i; j++){
                    if(buffs_x[j] == x && buffs_y[j] == y){
                        situation_used = true;
                        break;
                    }
                }
            }while(situation_used == true);
        }
        buffs_x[i] = x;
        buffs_y[i] = y;
        Buffs[i].set_x(x);
        Buffs[i].set_y(y);
    }
    delete [] buffs_x;
    delete [] buffs_y;
}
void RandomMap::characterA_cate_decide(){
    characterA_cates = (characterA_cates + 1) % 5;
    switch(characterA_cates){
    case 0: choosecharacterAButton->setText("Character A:\nirasutoya\nclick to switch"); characterA.set_category(0);  break;
    case 1: choosecharacterAButton->setText("Character A:\npink cat\nclick to switch"); characterA.set_category(1);  break;
    case 2: choosecharacterAButton->setText("Character A:\nblack cat\nclick to switch"); characterA.set_category(2);  break;
    case 3: choosecharacterAButton->setText("Character A:\nchoco icecream\nclick to switch"); characterA.set_category(3);  break;
    case 4: choosecharacterAButton->setText("Character A:\nsnowman\nclick to switch"); characterA.set_category(4);  break;
    default: break;
    }
}
void RandomMap::characterB_cate_decide(){
    characterB_cates = (characterB_cates + 1) % 5;
    switch(characterB_cates){
    case 0: choosecharacterBButton->setText("Character B:\nirasutoya\nclick to switch"); characterB.set_category(0); break;
    case 1: choosecharacterBButton->setText("Character B:\npink cat\nclick to switch"); characterB.set_category(1); break;
    case 2: choosecharacterBButton->setText("Character B:\nblack cat\nclick to switch"); characterB.set_category(2); break;
    case 3: choosecharacterBButton->setText("Character B:\nchoco icecream\nclick to switch"); characterB.set_category(3); break;
    case 4: choosecharacterBButton->setText("Character B:\nsnowman\nclick to switch"); characterB.set_category(4); break;
    default: break;
    }
}
void RandomMap::save(){

    QJsonObject jsonObject;
    QString fileName = QFileDialog::getSaveFileName(this, "Save");
    if(fileName.isEmpty()) return;
    QFile file(fileName);
    jsonObject["gamemode"] = gamemode;
    jsonObject["level"] = level;
    jsonObject["mapheight"] = mapheight;
    jsonObject["mapwidth"] = mapwidth;
    jsonObject["cubenum"] = cubenum;
    jsonObject["cube_categories"] = cube_categories;
    jsonObject["buffnum"] = buffnum;
    jsonObject["gradeA"] = gradeA;
    jsonObject["gradeB"] = gradeB;
    jsonObject["bonus_basic"] = bonus_basic;
    jsonObject["characterA_cates"] = characterA_cates;
    jsonObject["characterB_cates"] = characterB_cates;
    jsonObject["timeLeft"] = timeLeft;
    jsonObject["hinttimeLeft"] = hinttimeLeft;
    jsonObject["stateLabel/text"] = stateLabel->text();
    jsonObject["gradeALabel/text"] = gradeALabel->text();
    jsonObject["gradeBLabel/text"] = gradeBLabel->text();
    jsonObject["hinttimerLabel/text"] = hinttimerLabel->text();
    jsonObject["timerLabel/text"] = timerLabel->text();
    jsonObject["hint_timer/Active"] = hint_timer->isActive();
    jsonObject["freeze_timer/Active"] = freeze_timer->isActive();
    jsonObject["Adizzy_timer/Active"] = Adizzy_timer->isActive();
    jsonObject["Bdizzy_timer/Active"] = Bdizzy_timer->isActive();

    characterA.saveCharacter(0, jsonObject);
    characterB.saveCharacter(1, jsonObject);
    if(Cubes != nullptr && Map_Cubes != nullptr && Buffs != nullptr) {
        saveCubes(jsonObject);
        saveBuffs(jsonObject);
    }
    QJsonDocument jsonDoc(jsonObject);
    QFile saveFile(fileName);
    if (!saveFile.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Warning", "Failed to save.: " + file.errorString());
        return;
    }
    saveFile.write(jsonDoc.toJson());

}
void RandomMap::open(){

    QString fileName = QFileDialog::getOpenFileName(this, "Open");
    if(fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Warning", "Failed to open.: " + file.errorString());
        return;
    }
    QByteArray saveData = file.readAll();
    QJsonDocument jsonDoc(QJsonDocument::fromJson(saveData));
    QJsonObject jsonObject = jsonDoc.object();

    game_running = false;
    before_start = false;
    game_paused = true;
    game_time_over = false;

    gamemode = jsonObject["gamemode"].toInt();
    level = jsonObject["level"].toInt();
    mapheight = jsonObject["mapheight"].toInt();
    mapwidth = jsonObject["mapwidth"].toInt();
    cubenum = jsonObject["cubenum"].toInt();
    cube_categories = jsonObject["cube_categories"].toInt();
    buffnum = jsonObject["buffnum"].toInt();
    gradeA = jsonObject["gradeA"].toInt();
    gradeB = jsonObject["gradeB"].toInt();
    bonus_basic = jsonObject["bonus_basic"].toInt();
    characterA_cates = jsonObject["characterA_cates"].toInt();
    characterB_cates = jsonObject["characterB_cates"].toInt();
    timeLeft = jsonObject["timeLeft"].toInt();
    hinttimeLeft = jsonObject["hinttimeLeft"].toInt();
    stateLabel->setText(jsonObject["stateLabel/text"].toString());
    gradeALabel->setText(jsonObject["gradeALabel/text"].toString());
    gradeBLabel->setText(jsonObject["gradeBLabel/text"].toString());
    hinttimerLabel->setText(jsonObject["hinttimerLabel/text"].toString());
    timerLabel->setText(jsonObject["timerLabel/text"].toString());
    bool active = jsonObject["hint_timer/Active"].toBool();
    if(active) hint_timer -> start();
    else hint_timer->stop();

    active = jsonObject["freeze_timer/Active"].toBool();
    if(active) freeze_timer -> start();
    else freeze_timer->stop();

    active = jsonObject["Adizzy_timer/Active"].toBool();
    if(active) Adizzy_timer -> start();
    else Adizzy_timer->stop();

    active = jsonObject["Bdizzy_timer/Active"].toBool();
    if(active) Bdizzy_timer -> start();
    else Bdizzy_timer->stop();


    delete[] Cubes;
    delete[] Map_Cubes;
    delete[] Buffs;

    Cubes = new Cube[(mapwidth+2)*(mapheight+2)];
    Map_Cubes = new Cube*[cubenum];
    for(int i = 1; i <= mapheight; i++){
        for(int j = 1; j <= mapwidth; j++){
            Map_Cubes[(i-1)*mapwidth+j-1] = &Cubes[i*(mapwidth+2)+j];
        }
    }
    Buffs = new Buff[buffnum];

    loadCubes(jsonObject);

    loadBuffs(jsonObject);

    characterA.loadCharacter(0, jsonObject);
    characterB.loadCharacter(1, jsonObject);

    update();

}

void RandomMap::saveCubes(QJsonObject &jsonObject){
    for(int i = 0; i < (mapwidth + 2)*(mapheight + 2); i++)
        Cubes[i].saveCube(i, jsonObject);
}
void RandomMap::loadCubes(QJsonObject &jsonObject){
    for(int i = 0; i < (mapwidth + 2)*(mapheight + 2); i++)
        Cubes[i].loadCube(i, jsonObject);
}
void RandomMap::saveBuffs(QJsonObject &jsonObject){
    for(int i = 0; i < buffnum; i++)
        Buffs[i].saveBuff(i, jsonObject);
}
void RandomMap::loadBuffs(QJsonObject &jsonObject){
    for(int i = 0; i < buffnum; i++)
        Buffs[i].loadBuff(i, jsonObject);
}
