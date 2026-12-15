#include "reloj.h"
#include <QTime>
#include <QThread>

Reloj::Reloj(QObject *parent) : QThread(parent)
{
}

Reloj::~Reloj()
{
    // Asegurarse de detener el hilo correctamente
    requestInterruption();
    quit();
    wait();
}

void Reloj::run()
{
    while (!isInterruptionRequested()) {
        // Obtener hora actual en formato 24h
        QString hora = QTime::currentTime().toString("HH:mm:ss");

        // Emitir señal con la hora actualizada
        emit actualizarHora(hora);

        // Dormir 1 segundo antes de volver a actualizar
        QThread::sleep(1);
    }
}


