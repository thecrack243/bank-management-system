#ifndef TOAST_H
#define TOAST_H

#include <QWidget>
#include <QLabel>
#include <QPropertyAnimation>
#include <QTimer>

class Toast : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(float opacity READ opacity WRITE setOpacity)

public:
    enum Type { Success, Error, Warning, Info };

    explicit Toast(QWidget *parent = nullptr);

    void showMessage(const QString &message, Type type = Info, int duration = 3000);

    float opacity() const { return m_opacity; }
    void setOpacity(float opacity);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QLabel *m_label;
    QPropertyAnimation *m_fadeInAnimation;
    QPropertyAnimation *m_fadeOutAnimation;
    QTimer *m_timer;
    float m_opacity;

    void setupUI();
    QString typeToColor(Type type);
    QString typeToIcon(Type type);
};

#endif // TOAST_H
