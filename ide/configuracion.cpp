#include "configuracion.h"
#include "ui_configuracion.h"
#include <QSettings>
#include <QFontDatabase>
#include <QFileDialog>
#include <QMessageBox>
#include <QColor>
#include <QTableWidgetItem>

configuracion::configuracion(QWidget *parent)
    : QTabWidget(parent)
    , ui(new Ui::configuracion)
{
    ui->setupUi(this);



    highlighterEjemplo = new SyntaxHighlighter(ui->CampoEjemplo->document());

    //
    // Texto del ejemplo
    //
    ui->CampoEjemplo->setPlainText(
        R"(INT main(VOID) {
    //Esto es un codigo de ejemplo :)
    INT numeroEntero = 25; // Signos: = ;

    FLOAT precioFlotante = 99.99f; // Signos: = . f ;

    STD::STRING nombre = "Mundo"; // Signos: = ;
    STD::STRING saludo = "Hola, "; // Cadena de texto: "Hola, "

    // Operación simple (Signos: +, -, *, /)
    INT resultadoSuma = numeroEntero + 5; // Palabra reservada: INT, Signos: = + ;

    STD::COUT << saludo << nombre << "!" << STD::ENDL; // Signos: <<

    STD::COUT << "Número Entero: " << numeroEntero << STD::ENDL;

    STD::COUT << "Precio Flotante: $" << precioFlotante << STD::ENDL;

    STD::COUT << "Resultado de la suma (Entero + 5): " << resultadoSuma << STD::ENDL;

   :RETURN
    RETURN 0; // Signos: ;
}
)"
        );



    // Tablas de colores
    generarTablaColores(ui->tablaCMYK);
    generarTablaColores(ui->tablaHSL);
    generarTablaColores(ui->tablaHSV);
    generarTablaColores(ui->tablaRGB);
    generarTablaColores(ui->tablaSwatches);


    // Listas de fuente / estilo / tamaño
    QFontDatabase db;
    ui->listafuentes->addItems(db.families());

    ui->listaEstilo->addItems({"Normal", "Bold", "Italic"});
    ui->listaTamano->addItems({"8","10","12","14","16","18","20","24","28","32"});

    connect(ui->listafuentes, &QListWidget::currentItemChanged,
            this, &configuracion::actualizarVistaPrevia);
    connect(ui->listaEstilo, &QListWidget::currentItemChanged,
            this, &configuracion::actualizarVistaPrevia);
    connect(ui->listaTamano, &QListWidget::currentItemChanged,
            this, &configuracion::actualizarVistaPrevia);

    // Cargar configuraciones
    cargarConfiguracion();
    cargarColores();

    // Config lista de categorias modificables con la paleta de colores
    ui->listaModColor->addItems({
        "GENERAL",
        "RESERVADAS",
        "COMENTARIOS",
        "CADENAS",
        "IDENTIFICADORES",
        "ENTEROS",
        "FLOTANTES",
        "SIGNOS",
        "FUNCIONES",
        "ESTRUCTURAS",
        "TIPOSDEDATOS",
        "ESTRUCTURASBASICAS",
        "PROTECCION",
        "CATEGORIA_TOTAL"
    });

    // Conectar botones con las rutas asignadas por el usuario
    connect(ui->buscarRutaTrabajo, &QPushButton::clicked, this, &configuracion::buscarRutaTrabajo);
    connect(ui->buscarRutaEnsamblador, &QPushButton::clicked, this, &configuracion::buscarRutaEnsamblador);
    connect(ui->buscarRutaDOS, &QPushButton::clicked, this, &configuracion::buscarRutaDOS);
    connect(ui->aplicarRutas, &QPushButton::clicked, this, &configuracion::aplicarRutas);
}

configuracion::~configuracion()
{
    delete ui;
}

void configuracion::actualizarVistaPrevia()
{
    if (!ui->listafuentes->currentItem() ||
        !ui->listaEstilo->currentItem() ||
        !ui->listaTamano->currentItem())
        return;

    QString fuente = ui->listafuentes->currentItem()->text();
    QString estilo = ui->listaEstilo->currentItem()->text();
    int tamano = ui->listaTamano->currentItem()->text().toInt();

    QFont font(fuente);

    if (estilo == "Bold") font.setBold(true);
    else if (estilo == "Italic") font.setItalic(true);

    font.setPointSize(tamano);

    ui->CampoEjemplo->setFont(font);
}

void configuracion::cargarConfiguracion()
{
    QSettings settings("config.ini", QSettings::IniFormat);

    QString fuente = settings.value("Fuente/tipo", "Arial").toString();
    QString estilo = settings.value("Fuente/estilo", "Normal").toString();
    int tamano = settings.value("Fuente/tamano", 12).toInt();

    auto items = ui->listafuentes->findItems(fuente, Qt::MatchExactly);
    if (!items.isEmpty()) ui->listafuentes->setCurrentItem(items.first());

    items = ui->listaEstilo->findItems(estilo, Qt::MatchExactly);
    if (!items.isEmpty()) ui->listaEstilo->setCurrentItem(items.first());

    items = ui->listaTamano->findItems(QString::number(tamano), Qt::MatchExactly);
    if (!items.isEmpty()) ui->listaTamano->setCurrentItem(items.first());
}

void configuracion::guardarConfiguracion()
{
    QSettings settings("config.ini", QSettings::IniFormat);

    settings.setValue("Fuente/tipo", ui->listafuentes->currentItem()->text());
    settings.setValue("Fuente/estilo", ui->listaEstilo->currentItem()->text());
    settings.setValue("Fuente/tamano", ui->listaTamano->currentItem()->text().toInt());
}

void configuracion::on_aplicarConfiguracion_clicked()
{
    QSettings settings("config.ini", QSettings::IniFormat);

    QString fuente = ui->listafuentes->currentItem()->text();
    QString estilo = ui->listaEstilo->currentItem()->text();
    int tamano = ui->listaTamano->currentItem()->text().toInt();

    settings.setValue("Fuente/tipo", fuente);
    settings.setValue("Fuente/estilo", estilo);
    settings.setValue("Fuente/tamano", tamano);

    emit configuracionAplicada(fuente, estilo, tamano);


    int categoria = ui->listaModColor->currentRow();

    if (categoria >= 0 && colorSeleccionado.isValid()) {
        settings.setValue(QString("Colores/%1").arg(categoria),
                          colorSeleccionado.name(QColor::HexRgb));

        emit colorAplicado(categoria, colorSeleccionado);
    }

    QMessageBox::information(this, "Aplicado",
                             "La fuente y los colores se han aplicado correctamente.");
}

void configuracion::buscarRutaTrabajo()
{
    QString ruta = QFileDialog::getExistingDirectory(this, "Seleccionar ruta");
    if (!ruta.isEmpty())
        ui->insertarRutaTrabajo->setPlainText(ruta);
}

void configuracion::buscarRutaEnsamblador()
{
    QString ruta = QFileDialog::getExistingDirectory(this, "Seleccionar ruta");
    if (!ruta.isEmpty())
        ui->insertarRutaEnsamblador->setPlainText(ruta);
}

void configuracion::buscarRutaDOS()
{
    QString ruta = QFileDialog::getExistingDirectory(this, "Seleccionar ruta");
    if (!ruta.isEmpty())
        ui->insertarRutaDOS->setPlainText(ruta);
}

void configuracion::aplicarRutas()
{
    QSettings settings("config.ini", QSettings::IniFormat);

    settings.setValue("General/rutaTrabajo", ui->insertarRutaTrabajo->toPlainText());
    settings.setValue("General/rutaEnsamblador", ui->insertarRutaEnsamblador->toPlainText());
    settings.setValue("General/rutaDOS", ui->insertarRutaDOS->toPlainText());

    settings.sync();

    QMessageBox::information(this, "Rutas aplicadas",
                             "Las rutas fueron asignadas correctamente.");

    emit rutasAplicadas();
}

void configuracion::generarTablaColores(QTableWidget *tabla)
{
    tabla->setRowCount(12);
    tabla->setColumnCount(18);
    tabla->horizontalHeader()->setVisible(false);
    tabla->verticalHeader()->setVisible(false);

    tabla->setSelectionMode(QAbstractItemView::SingleSelection);
    tabla->setSelectionBehavior(QAbstractItemView::SelectItems);

    tabla->horizontalHeader()->setDefaultSectionSize(16);
    tabla->verticalHeader()->setDefaultSectionSize(16);

    for (int r = 0; r < 12; r++) {
        for (int c = 0; c < 18; c++) {

            QColor color = QColor::fromHsv(
                (c * 20) % 360,
                255,
                255 - r * 20
                );

            QTableWidgetItem *item = new QTableWidgetItem();
            item->setBackground(color);
            item->setData(Qt::UserRole, color);
            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);

            tabla->setItem(r, c, item);
        }
    }

    connect(tabla, &QTableWidget::cellClicked, this,
            [=](int row, int col)
            {
                QTableWidgetItem *item = tabla->item(row, col);
                if (!item) return;

                colorSeleccionado = item->data(Qt::UserRole).value<QColor>();
                colorActual = colorSeleccionado;

                int categoria = ui->listaModColor->currentRow();
                if (categoria >= 0)
                {
                    nuevoColorEjemplo[categoria] = colorSeleccionado;
                    actualizarEjemplo();
                }
            });
}

void configuracion::cargarColores()
{
    QSettings settings("config.ini", QSettings::IniFormat);
    QString col = settings.value("Colores/ultimoColor", "#000000").toString();
    colorActual = QColor(col);
}

void configuracion::on_listaModColor_itemClicked(QListWidgetItem *item)
{
    int categoria = ui->listaModColor->row(item);

    QColor color = highlighterEjemplo->getColor((SyntaxHighlighter::Categoria)categoria);

    colorSeleccionado = color;
    nuevoColorEjemplo[categoria] = color;

    actualizarEjemplo();
}

void configuracion::actualizarEjemplo()
{
    for (int i = 0; i < 10; i++)
    {
        if (nuevoColorEjemplo[i].isValid()) {
            highlighterEjemplo->setColor(
                (SyntaxHighlighter::Categoria)i,
                nuevoColorEjemplo[i]
                );
        }
    }

    highlighterEjemplo->rehighlight();
}








