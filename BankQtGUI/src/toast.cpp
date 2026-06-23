#include "toast.h"
#include <QPainter>
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>
#include <QTimer>

Toast::Toast(QWidget *parent)
    : QWidget(parent)
    , m_opacity(0.0f)
{
    setupUI();

    m_fadeInAnimation = new QPropertyAnimation(this, "opacity", this);
    m_fadeInAnimation->setDuration(300);
    m_fadeInAnimation->setStartValue(0.0f);
    m_fadeInAnimation->setEndValue(1.0f);

    m_fadeOutAnimation = new QPropertyAnimation(this, "opacity", this);
    m_fadeOutAnimation->setDuration(300);
    m_fadeOutAnimation->setStartValue(1.0f);
    m_fadeOutAnimation->setEndValue(0.0f);

    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    connect(m_timer, &QTimer::timeout,
        this,
        [this]() {
            m_fadeOutAnimation->start();
        });
    connect(m_fadeOutAnimation, &QPropertyAnimation::finished, this, &QWidget::hide);

    hide();
}

void Toast::setupUI()
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);

    m_label = new QLabel(this);
    m_label->setAlignment(Qt::AlignCenter);
    m_label->setStyleSheet("color: white; font-size: 14px; font-weight: bold; padding: 12px 24px;");

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 80));
    shadow->setOffset(0, 4);
    setGraphicsEffect(shadow);
}

void Toast::showMessage(const QString &message, Type type, int duration)
{
    m_label->setText(typeToIcon(type) + " " + message);
    m_label->adjustSize();

    int width = m_label->width() + 40;
    int height = m_label->height() + 20;

    // Position at bottom center of parent
    if (parentWidget()) {
        int x = (parentWidget()->width() - width) / 2;
        int y = parentWidget()->height() - height - 40;
        setGeometry(x, y, width, height);
    }

    show();
    raise();
    m_fadeInAnimation->start();
    m_timer->start(duration);
}

void Toast::setOpacity(float opacity)
{
    m_opacity = opacity;
    update();
}

void Toast::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setOpacity(m_opacity);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(30, 41, 59));
    painter.drawRoundedRect(rect(), 8, 8);
}

QString Toast::typeToColor(Type type)
{
    switch (type) {
    case Success: return "#10b981";
    case Error: return "#ef4444";
    case Warning: return "#f59e0b";
    default: return "#3b82f6";
    }
}

QString Toast::typeToIcon(Type type)
{
    switch (type) {
    case Success: return "✓";
    case Error: return "✗";
    case Warning: return "⚠";
    default: return "ℹ";
    }
}
