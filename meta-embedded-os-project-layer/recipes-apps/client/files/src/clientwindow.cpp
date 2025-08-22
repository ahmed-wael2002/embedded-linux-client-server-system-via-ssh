#include "clientwindow.h"
#include <QVBoxLayout>
#include <QWidget>
#include <QMessageBox>

ClientWindow::ClientWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Create central widget and layout
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    
    // Create button
    button = new QPushButton("Increment Progress", this);
    button->setEnabled(false);
    
    // Add button to layout
    layout->addWidget(button);
    setCentralWidget(centralWidget);
    
    // Create socket
    socket = new QTcpSocket(this);
    
    // Connect signals
    connect(button, &QPushButton::clicked, this, &ClientWindow::onButtonClicked);
    connect(socket, &QTcpSocket::connected, this, &ClientWindow::onConnected);
    connect(socket, QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::error),
            this, &ClientWindow::onError);
    
    // Connect to server
    socket->connectToHost("localhost", PORT);
}

ClientWindow::~ClientWindow()
{
    socket->disconnectFromHost();
}

void ClientWindow::onButtonClicked()
{
    if (socket->state() == QAbstractSocket::ConnectedState) {
        socket->write("INCREMENT");
    }
}

void ClientWindow::onConnected()
{
    button->setEnabled(true);
}

void ClientWindow::onError(QAbstractSocket::SocketError socketError)
{
    QMessageBox::critical(this, "Error", 
                         QString("Connection error: %1").arg(socket->errorString()));
    button->setEnabled(false);
} 