#ifndef CLIENTWINDOW_H
#define CLIENTWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>
#include <QPushButton>

class ClientWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ClientWindow(QWidget *parent = nullptr);
    ~ClientWindow();

private slots:
    void onButtonClicked();
    void onConnected();
    void onError(QAbstractSocket::SocketError socketError);

private:
    QTcpSocket *socket;
    QPushButton *button;
    const quint16 PORT = 12345;
};

#endif // CLIENTWINDOW_H 