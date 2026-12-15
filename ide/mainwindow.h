#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSettings>
#include "reloj.h"
#include "editortexto.h"
#include "analizadores.h"
#include "configuracion.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionNuevo_triggered();
    void on_actionAbrir_triggered();
    bool on_actionGuardar_triggered();
    bool on_actionGuardarComo_triggered();
    void on_actionCompilar_triggered();
    void on_Compile_triggered();
    void cargarTabla();

    void on_actionConfiguracion_triggered();
    void aplicarConfiguracionDesdeDialogo(QString fuente, QString estilo, int tamano);

private:
    Ui::MainWindow *ui;
    Reloj *reloj;
    EditorTexto *editor;
    analizadores *analizador;

    QString rutaTrabajo;

    void cargarRutaTrabajo();
};

#endif // MAINWINDOW_H


