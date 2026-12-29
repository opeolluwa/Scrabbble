//
// Created by URANIUM on 29/12/2026.
//

#ifndef SCRABBLE_WINDOW_H
#define SCRABBLE_WINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class Window;
}
QT_END_NAMESPACE

class Window : public QMainWindow {
    Q_OBJECT

public:
    explicit Window(QWidget* parent = nullptr);
    ~Window() override;

private:
    Ui::Window* ui;
};

#endif // SCRABBLE_WINDOW_H
