#include "serverwindow.h"
#include <QVBoxLayout>
#include <QWidget>
#include <QMessageBox>

ServerWindow::ServerWindow(QWidget *parent)
    : QMainWindow(parent)
    , clientSocket(nullptr)
{
    // Create central widget and layout
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    
    // Create progress bar
    progressBar = new QProgressBar(this);
    progressBar->setRange(0, 100);
    progressBar->setValue(0);
    
    // Add progress bar to layout
    layout->addWidget(progressBar);
    setCentralWidget(centralWidget);
    
    // Create server
    server = new QTcpServer(this);
    
    // Connect signals
    connect(server, &QTcpServer::newConnection, this, &ServerWindow::onNewConnection);
    
    // Start listening
    if (!server->listen(QHostAddress::Any, PORT)) {
        QMessageBox::critical(this, "Error", 
                            QString("Unable to start the server: %1").arg(server->errorString()));
        close();
    }
}

ServerWindow::~ServerWindow()
{
    if (clientSocket) {
        clientSocket->disconnectFromHost();
    }
    server->close();
}

void ServerWindow::onNewConnection()
{
    if (clientSocket) {
        clientSocket->disconnectFromHost();
    }
    
    clientSocket = server->nextPendingConnection();
    connect(clientSocket, &QTcpSocket::disconnected, this, &ServerWindow::onClientDisconnected);
    connect(clientSocket, &QTcpSocket::readyRead, this, &ServerWindow::onReadyRead);
}

void ServerWindow::onClientDisconnected()
{
    clientSocket->deleteLater();
    clientSocket = nullptr;
}

void ServerWindow::onReadyRead()
{
    QByteArray data = clientSocket->readAll();
    if (data == "INCREMENT") {
        int currentValue = progressBar->value();
        if (currentValue < 100) {
            progressBar->setValue(currentValue + 10);
        }
    }
} 