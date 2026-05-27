#include "app/QrCodeDialog.h"

#include "third_party/qrcodegen/qrcodegen.hpp"

#include <QDialogButtonBox>
#include <QImage>
#include <QLabel>
#include <QPainter>
#include <QPixmap>
#include <QVBoxLayout>

#include <algorithm>
#include <exception>

namespace pp {

namespace {

QImage makeQrImage(const QString& payload, int targetSize)
{
    const QByteArray utf8 = payload.toUtf8();
    const qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText(
        utf8.constData(),
        qrcodegen::QrCode::Ecc::MEDIUM);

    const int modules = qr.getSize();
    constexpr int border = 4;
    const int total = modules + border * 2;
    const int scale = std::max(1, targetSize / total);
    const int imageSize = total * scale;

    QImage image(imageSize, imageSize, QImage::Format_RGB32);
    image.fill(Qt::white);

    QPainter painter(&image);
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);
    for (int y = 0; y < modules; ++y) {
        for (int x = 0; x < modules; ++x) {
            if (qr.getModule(x, y)) {
                painter.fillRect(
                    (x + border) * scale,
                    (y + border) * scale,
                    scale,
                    scale,
                    Qt::black);
            }
        }
    }

    return image;
}

} // namespace

QrCodeDialog::QrCodeDialog(const QString& payload, QWidget* parent)
    : QDialog(parent), _payload(payload)
{
    setWindowTitle(QStringLiteral("二维码"));
    resize(420, 460);

    _imageLabel = new QLabel(this);
    _imageLabel->setMinimumSize(360, 360);
    _imageLabel->setAlignment(Qt::AlignCenter);

    _statusLabel = new QLabel(this);
    _statusLabel->setAlignment(Qt::AlignCenter);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(_imageLabel, 1);
    layout->addWidget(_statusLabel);
    layout->addWidget(buttons);
    setLayout(layout);

    renderPayload();
}

void QrCodeDialog::renderPayload()
{
    try {
        const QImage image = makeQrImage(_payload, 360);
        _statusLabel->setText(QStringLiteral("已生成"));
        _imageLabel->setPixmap(QPixmap::fromImage(image).scaled(
            _imageLabel->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation));
    } catch (const std::exception& ex) {
        _statusLabel->setText(QStringLiteral("二维码生成失败：%1").arg(QString::fromLocal8Bit(ex.what())));
    } catch (...) {
        _statusLabel->setText(QStringLiteral("二维码生成失败"));
    }
}

} // namespace pp
