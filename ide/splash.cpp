#include "splash.h"
#include "ui_splash.h"
#include <QPixmap>

splash::splash(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::splash)
{
    ui->setupUi(this);

    QPixmap pix(":/Imagenes/Imagenes/SplashScreenV2.png");
    ui -> Label ->setPixmap(pix);
    ui -> Label ->setScaledContents(true);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout,this,&splash::close);
    timer->start(3000);//3 segundos
}

splash::~splash()
{
    delete ui;
}
