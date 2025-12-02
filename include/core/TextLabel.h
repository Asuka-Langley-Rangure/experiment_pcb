#pragma once

#include <QJsonObject>
#include <QPointF>
#include <QString>

class TextLabel {
public:
    TextLabel() = default;
    TextLabel(QString text, const QPointF& position, double size, QString fontFamily);

    const QString& text() const;
    void setText(const QString& text);

    QPointF position() const;
    void setPosition(const QPointF& pos);

    double size() const;
    void setSize(double size);

    QString fontFamily() const;
    void setFontFamily(const QString& family);

    QJsonObject toJson() const;
    static TextLabel fromJson(const QJsonObject& obj);

private:
    QString m_text{"TEXT"};
    QPointF m_position{0.0, 0.0};
    double m_size{1.0};
    QString m_fontFamily{"Helvetica"};
};




