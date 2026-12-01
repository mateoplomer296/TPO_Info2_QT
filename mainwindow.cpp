#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QByteArray>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_port = nullptr;    // indica que el objeto puerto no esta creado;
    m_portName = "";

    connect(ui->pushButtonConectar, &QPushButton::clicked,
            this, &MainWindow::pushButtonConectarDesconectarClicked);

    //connect(ui->pushButtonEnviar, &QPushButton::clicked,
            //this, &MainWindow::pushButtonEnviarClicked);

    //connect(ui->pushButtonBorrar, &QPushButton::clicked,
           // this, &MainWindow::pushButtonBorrarClicked);

    static const uint8_t MAPA_TECLAS[NUMTECLAS] =
    {
        0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26, 28, 30, 31,  // blancas
        1, 3, 5, 8, 10, 13, 15, 17, 20, 22, 25, 27, 29                          // negras
    };


    QList<QPushButton*> teclas = ui->grupoTeclado->findChildren<QPushButton*>();
    std::sort(teclas.begin(), teclas.end(), [](QPushButton *a, QPushButton *b){ //ordeno las teclas del vector
        return a->objectName() < b->objectName();
    });
    for(uint8_t u=0; u < NUMTECLAS; u++)
    {
        uint8_t nota = MAPA_TECLAS[u];
        connect(teclas[u], &QPushButton::pressed,
                this, [this,nota](){EnviarTrama(0x01, nota,1);}); // presione la tecla
        connect(teclas[u], &QPushButton::released,
                this, [this,nota](){EnviarTrama(0x01, nota,0);}); // solte la tecla
    }
    const QList<QDial*>potenciometros = ui->grupoPotenciometros->findChildren<QDial*>();
    for(uint8_t i=0; i<NUMPOTENCIOMETROS; i++)
    {
        potenciometros[i]->setRange(0, 4095);
        potenciometros[i]->setTracking(false);// toma el ultimo valor antes de soltar el potenciometro
        connect(potenciometros[i], &QDial::valueChanged,
                this, [this, i](uint16_t valor){ManejoPotenciometros(i,valor);});
    }

    enumerarPuertos();
}

MainWindow::~MainWindow()
{
    delete m_port;
    delete ui;
}

void MainWindow::enumerarPuertos()
{
    ui->comboBoxPort->clear();

    QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();

    for (int i = 0; i < ports.size(); i++) {
        ui->comboBoxPort->addItem(ports.at(i).portName(), ports.at(i).portName());
    }
}

void MainWindow::pushButtonConectarDesconectarClicked()
{
    if (!m_port)  // me quiero conectar
    {
        m_portName = ui->comboBoxPort->currentData().toString();

        m_port = new QSerialPort(m_portName);

        m_port->setBaudRate(QSerialPort::Baud9600);
        m_port->setFlowControl(QSerialPort::NoFlowControl);
        m_port->setParity(QSerialPort::NoParity);
        m_port->setDataBits(QSerialPort::Data8);
        m_port->setStopBits(QSerialPort::OneStop);

        if(!m_port->open(QIODevice::ReadWrite))
        {
            QMessageBox::critical(this, "Error",
                                  QString("No se puede abrir el puerto %1:\n%2").
                                  arg(m_port->portName(), m_port->errorString()));
            delete m_port;
            m_port = nullptr;
        }
        else
        {
            ui->pushButtonConectar->setText("Desconectar");

           // connect(m_port, &QSerialPort::readyRead,
                   // this, &MainWindow::datosRecibidos);
        }
    }
    else    // me quiero desconectar
    {
        m_port->close();
        delete m_port;
        m_port = nullptr;
        ui->pushButtonConectar->setText("Conectar");
    }
}

/*
void MainWindow::pushButtonEnviarClicked()
{
    if(m_port)    // chequeo que el port este abierto
    {
        QByteArray aux;
        aux.append(ui->lineEdit->text().toLatin1());
        aux.append('|');
        for(int i=0;i<NUMPOTENCIOMETROS;i++)
        {
            aux.append(QByteArray::number(valores[i]));
            aux.append('|');
        }
        aux.append('%');
        ui->plainTextEdit->insertPlainText(aux);
        m_port->write(aux);

        ui->lineEdit->clear();
    }
    else
    {
        QMessageBox::critical(this, "Error",
                              QString("No hay ning�n puerto abierto"));
    }
}
*/

void MainWindow:: EnviarTrama(uint8_t tipo, uint8_t id, uint16_t valor)
{
    static const char* NOMBRES_POT[NUMPOTENCIOMETROS] = {"Attack", "Decay", "Sustain", "Release", "Mod Freq", "FM index", "Volumen"};

    if(m_port)
    {
        QByteArray aux;
        aux.append('$');
        switch(tipo)
        {
            case 0x01:
                aux.append('T');
                aux.append('|');
                aux.append(QByteArray::number(id));
                aux.append('|');
                aux.append(QByteArray::number(valor));
                aux.append('|');
                break;
            case 0x02:
                aux.append('P');
                aux.append('|');
                aux.append(QByteArray::number(id));
                aux.append('|');
                aux.append(QByteArray::number(valor));
                aux.append('|');

                if(id < NUMPOTENCIOMETROS)
                {
                    ui->plainTextEdit->appendPlainText(QString("%1 : %2").arg(NOMBRES_POT[id]).arg(valor));
                }
                break;
        }
        aux.append('#');
        aux.append('\0');
        m_port->write(aux);
    }
    else
    {
        QMessageBox::critical(this, "Error",
                              QString("No hay ning�n puerto abierto"));
    }
}
/*
void MainWindow::datosRecibidos()
{
    QByteArray aux;
    aux.resize(m_port->bytesAvailable());

    m_port->read(aux.data(), aux.size());

    ui->plainTextEditRX->appendPlainText(QString::fromLatin1(aux));
}



void MainWindow:: pushButtonBorrarClicked()
{
    ui->lineEdit->clear();
}
*/

void MainWindow::ManejoPotenciometros(uint8_t i, uint16_t valor)
{
    EnviarTrama(0x02, i, valor);
}

