#ifndef RELOJ_H
#define RELOJ_H

#include <QThread>
#include <QString>

class Reloj : public QThread
{
    Q_OBJECT

public:
    explicit Reloj(QObject *parent = nullptr);
    ~Reloj();

signals:
    void actualizarHora(QString hora);

protected:
    void run() override;
};

#endif // RELOJ_H

