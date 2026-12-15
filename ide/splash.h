#ifndef SPLASH_H
#define SPLASH_H

#include <QDialog>
#include <QTimer>

namespace Ui {
class splash;
}

class splash : public QDialog
{
    Q_OBJECT

public:
    explicit splash(QWidget *parent = nullptr);
    ~splash();

private:
    Ui::splash *ui;
    QTimer *timer;
};

#endif // SPLASH_H
