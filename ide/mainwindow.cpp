#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Cargar ruta de trabajo desde config.ini
    cargarRutaTrabajo();

    // Crear editor pasándole el directorio de trabajo
    editor = new EditorTexto(ui->plainTextEdit, ui->nombreArchivo, ui->displayFilaColumna, rutaTrabajo, this);

    analizador = new analizadores();

    // Reloj
    reloj = new Reloj(this);

    connect(reloj, &Reloj::actualizarHora, ui->displayReloj, &QLabel::setText);
    reloj->start();

    // Tabla de tokens
    ui->tableToken->setColumnCount(3);
    QStringList headers;
    headers << "Token" << "Lexema" << "Renglon";
    ui->tableToken->setHorizontalHeaderLabels(headers);
    ui->tableToken->setEditTriggers(QTableWidget::NoEditTriggers);

    // Cargar fuente desde configuración
    QSettings settings("config.ini", QSettings::IniFormat);

    QString fuente = settings.value("Fuente/tipo", "Arial").toString();
    QString estilo = settings.value("Fuente/estilo", "Normal").toString();
    int tamano    = settings.value("Fuente/tamano", 12).toInt();

    QFont font(fuente, tamano);

    if (estilo == "Bold") font.setBold(true);
    else if (estilo == "Italic") font.setItalic(true);

    editor->aplicarFuente(font);
}

MainWindow::~MainWindow()
{
    reloj->requestInterruption();
    reloj->quit();
    reloj->wait();

    if (editor->maybeSave())
        delete ui;
}

void MainWindow::cargarRutaTrabajo()
{
    QSettings settings("config.ini", QSettings::IniFormat);
    rutaTrabajo = settings.value("General/rutaTrabajo", "").toString();

    if (rutaTrabajo.isEmpty())
        rutaTrabajo = QDir::homePath(); // valor por defecto
}

void MainWindow::on_actionNuevo_triggered() { editor->nuevo(); }
void MainWindow::on_actionAbrir_triggered() { editor->abrir(); }
bool MainWindow::on_actionGuardar_triggered() { return editor->guardar(); }
bool MainWindow::on_actionGuardarComo_triggered() { return editor->guardarComo(); }

void MainWindow::on_actionCompilar_triggered() { cargarTabla(); }
void MainWindow::on_Compile_triggered() { cargarTabla(); }

void MainWindow::cargarTabla()
{
    QString input = ui->plainTextEdit->toPlainText();
    std::string texto = input.toStdString();

    ui->tableToken->setRowCount(0);

    if (analizador)
    {
        int row = 0;
        std::vector<Token> tokens = analizador->lexico(texto);

        for (Token token : tokens)
        {
            ui->tableToken->insertRow(row);
            ui->tableToken->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(token.tipo)));
            ui->tableToken->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(token.lexema)));
            ui->tableToken->setItem(row, 2, new QTableWidgetItem(QString::number(token.linea)));
            row++;
        }
    }
}

void MainWindow::on_actionConfiguracion_triggered()
{
    configuracion *conf = new configuracion(this);
    conf->setWindowFlags(Qt::Window);

    //aplicar rutas
    connect(conf, &configuracion::rutasAplicadas, this, [=]() {
        cargarRutaTrabajo();
        editor->setRutaTrabajo(rutaTrabajo);
    });

    //aplicar fuente
    connect(conf, &configuracion::configuracionAplicada,
            this, &MainWindow::aplicarConfiguracionDesdeDialogo);

    //aplicar colores
    connect(conf, &configuracion::colorAplicado,
            editor, &EditorTexto::setColor);

    conf->show();
}

void MainWindow::aplicarConfiguracionDesdeDialogo(QString fuente, QString estilo, int tamano)
{
    QFont font(fuente, tamano);

    if (estilo == "Bold")
        font.setBold(true);
    else if (estilo == "Italic")
        font.setItalic(true);

    editor->aplicarFuente(font);

    // Recargar ruta de trabajo por si el usuario la cambió
    cargarRutaTrabajo();
    editor->setRutaTrabajo(rutaTrabajo);
}



