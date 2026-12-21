#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QHostAddress>

#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QTcpServer *server;
    QTcpSocket *clientSocket;

    // UDP: the client first sends "connect", then we reply to its address
    QUdpSocket *udpSocket;
    QHostAddress udpClientAddress;
    quint16 udpClientPort = 0;
    bool udpClientActive = false;

    int threshold = 50;

    QLineSeries *series;
    QChart *chart;
    QChartView *chartView;
    QValueAxis *axisX;
    QValueAxis *axisY;
    int timeIndex = 0;

    void updateTemperature(int value);
    void addToHistory(int value);
    void handleClientMessage(const QByteArray &data);
    void sendToClient(const QByteArray &data);
    bool clientConnected() const;
};

#endif
