#ifndef CONFIGURACION_H
#define CONFIGURACION_H

#include <QTabWidget>
#include <QColor>
#include <QTableWidget>
#include <QListWidgetItem>

#include "syntaxhighlighter.h"

namespace Ui {
class configuracion;
}

class configuracion : public QTabWidget
{
    Q_OBJECT

public:
    explicit configuracion(QWidget *parent = nullptr);
    ~configuracion();

signals:

    void configuracionAplicada(const QString &fuente,
                               const QString &estilo,
                               int tamano);


    void colorAplicado(int categoria, const QColor &color);


    void rutasAplicadas();

private slots:

    void actualizarVistaPrevia();


    void on_aplicarConfiguracion_clicked();


    void buscarRutaTrabajo();
    void buscarRutaEnsamblador();
    void buscarRutaDOS();
    void aplicarRutas();


    void on_listaModColor_itemClicked(QListWidgetItem *item);

private:
    Ui::configuracion *ui;


    SyntaxHighlighter *highlighterEjemplo;


    QColor colorSeleccionado;
    QColor colorActual;


    QColor nuevoColorEjemplo[10];


    void cargarConfiguracion();
    void guardarConfiguracion();
    void cargarColores();


    void generarTablaColores(QTableWidget *tabla);


    void actualizarEjemplo();
};

#endif // CONFIGURACION_H




