#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#define NUMTECLAS 32
#define NUMPOTENCIOMETROS 7

#include <QMainWindow>
#include <QSerialPort>
#include <QSerialPortInfo>

namespace Ui {
    class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

private slots:
   // void pushButtonEnviarClicked();
    void pushButtonConectarDesconectarClicked();
   // void datosRecibidos();
    //void pushButtonBorrarClicked();
    void ManejoPotenciometros(uint8_t i, uint16_t valor);
    void EnviarTrama(uint8_t tipo, uint8_t id, uint16_t valor);

private:
    QString m_portName;
    QSerialPort *m_port;

    uint8_t valores[NUMPOTENCIOMETROS]={0};
    void enumerarPuertos();

};

#endif // MAINWINDOW_H
