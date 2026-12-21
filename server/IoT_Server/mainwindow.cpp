#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QDebug>
#include <QVBoxLayout>
#include <QPainter>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    server = new QTcpServer(this);
    clientSocket = nullptr;
    udpSocket = new QUdpSocket(this);

    series = new QLineSeries();

    chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Temperature History");

    axisX = new QValueAxis();
    axisX->setTitleText("Time");
    axisX->setRange(0, 20);

    axisY = new QValueAxis();
    axisY->setTitleText("Temperature (°C)");
    axisY->setRange(0, 100);

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(chartView);

    ui->historyContainer->setLayout(layout);


    connect(server, &QTcpServer::newConnection, this, [=]() {

        clientSocket = server->nextPendingConnection();
        qDebug() << "Client Connected!";

        clientSocket->write("get Temp\n");
        clientSocket->flush();

        connect(clientSocket, &QTcpSocket::readyRead, this, [=]() {
            handleClientMessage(clientSocket->readAll());
        });
    });

    if (!server->listen(QHostAddress::Any, 8080))
        qDebug() << "Server could not start!";
    else
        qDebug() << "Server started on port 8080 (TCP)";

    // UDP on the same port
    if (!udpSocket->bind(QHostAddress::Any, 8080))
        qDebug() << "UDP socket could not start!";
    else
        qDebug() << "Server started on port 8080 (UDP)";

    connect(udpSocket, &QUdpSocket::readyRead, this, [=]() {
        while (udpSocket->hasPendingDatagrams())
        {
            QByteArray data;
            data.resize(int(udpSocket->pendingDatagramSize()));
            QHostAddress sender;
            quint16 senderPort;
            udpSocket->readDatagram(data.data(), data.size(), &sender, &senderPort);

            if (QString::fromUtf8(data).trimmed() == "connect")
            {
                udpClientAddress = sender;
                udpClientPort = senderPort;
                udpClientActive = true;
                qDebug() << "UDP Client Connected!";
                sendToClient("get Temp\n");
            }
            else if (udpClientActive && sender == udpClientAddress && senderPort == udpClientPort)
            {
                handleClientMessage(data);
            }
        }
    });


    connect(ui->applyButton, &QPushButton::clicked, this, [=]() {

        if (!clientConnected())
            return;

        int newThreshold = ui->thresholdLineEdit->text().toInt();
        threshold = newThreshold;

        QByteArray packet;
        packet.append("set threshold\n");
        packet.append(QString::number(threshold).toUtf8());
        packet.append("\n");

        sendToClient(packet);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::clientConnected() const
{
    return (clientSocket && clientSocket->state() == QAbstractSocket::ConnectedState)
           || udpClientActive;
}

void MainWindow::sendToClient(const QByteArray &data)
{
    if (clientSocket && clientSocket->state() == QAbstractSocket::ConnectedState)
    {
        clientSocket->write(data);
        clientSocket->flush();
    }
    else if (udpClientActive)
    {
        udpSocket->writeDatagram(data, udpClientAddress, udpClientPort);
    }
}

void MainWindow::handleClientMessage(const QByteArray &data)
{
    QString message = QString::fromUtf8(data).trimmed();

    bool ok;
    int temp = message.toInt(&ok);

    if (ok)
    {
        updateTemperature(temp);
        addToHistory(temp);

        sendToClient("get Temp\n");
    }
}

void MainWindow::updateTemperature(int value)
{
    ui->tempLabel->setText("Temperature: "
                           + QString::number(value) + " °C");

    ui->tempProgressBar->setValue(value);

    if (value >= threshold)
    {
        ui->ledindicator->setStyleSheet(
            "background-color: red;"
            "border-radius: 20px;"
            );
    }
    else
    {
        ui->ledindicator->setStyleSheet(
            "background-color: green;"
            "border-radius: 20px;"
            );
    }
}

void MainWindow::addToHistory(int value)
{
    series->append(timeIndex++, value);

    if (timeIndex > 20)
        axisX->setRange(timeIndex - 20, timeIndex);
}
