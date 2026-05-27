#pragma once

#include <QDialog>

class QLabel;

namespace pp {

class QrCodeDialog : public QDialog {
    Q_OBJECT
public:
    explicit QrCodeDialog(const QString& payload, QWidget* parent = nullptr);

private:
    void renderPayload();

    QString _payload;
    QLabel* _imageLabel = nullptr;
    QLabel* _statusLabel = nullptr;
};

} // namespace pp
