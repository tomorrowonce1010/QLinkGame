#pragma once

#include <QWidget>
#include <QPainter>
#include <vector>

class Path : public QWidget
{
    Q_OBJECT
public:
    Path(QWidget *parent = nullptr);
    ~Path();
    Path(const Path&);
    void set_points(std::vector<int> points);
    std::vector<int> get_points();
    void set_characterNumber(int characterNumber);
    int get_characterNumber();

private:
    std::vector<int> points;
    QColor color;
    int characterNumber;

};
