#include "core/TextLabel.h"

#include <QJsonArray>

TextLabel::TextLabel(QString text, const QPointF& position, double size, QString fontFamily)
    : m_text(std::move(text))
    , m_position(position)
    , m_size(size)
    , m_fontFamily(std::move(fontFamily)) {}

const QString& TextLabel::text() const { return m_text; }
void TextLabel::setText(const QString& text) { m_text = text; }

QPointF TextLabel::position() const { return m_position; }
void TextLabel::setPosition(const QPointF& pos) { m_position = pos; }

double TextLabel::size() const { return m_size; }
void TextLabel::setSize(double size) { m_size = size; }

QString TextLabel::fontFamily() const { return m_fontFamily; }
void TextLabel::setFontFamily(const QString& family) { m_fontFamily = family; }

QJsonObject TextLabel::toJson() const {
    return {
        {"text", m_text},
        {"position", QJsonArray{m_position.x(), m_position.y()}},
        {"size", m_size},
        {"font", m_fontFamily}
    };
}

TextLabel TextLabel::fromJson(const QJsonObject& obj) {
    const auto pos = obj["position"].toArray();
    return TextLabel(
        obj["text"].toString(),
        QPointF(pos[0].toDouble(), pos[1].toDouble()),
        obj["size"].toDouble(1.0),
        obj["font"].toString("Helvetica"));
}




