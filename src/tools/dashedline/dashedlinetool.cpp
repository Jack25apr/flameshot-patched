#include "dashedlinetool.h"
#include <QPainter>
#include <QPen>
DashedLineTool::DashedLineTool(QObject* parent) : LineTool(parent) {}
QIcon DashedLineTool::icon(const QColor& mainColor, bool isDark) const { const int s = 64; QPixmap pm(s, s); pm.fill(Qt::transparent); QPainter p(&pm); p.setRenderHint(QPainter::Antialiasing, true); QColor fg = (mainColor.isValid() && mainColor.alpha() > 0) ? mainColor : (isDark ? Qt::white : QColor("#222222")); if (isDark && fg.lightness() < 120) fg = Qt::white; if (!isDark && fg.lightness() > 180) fg = QColor("#222222"); QPen pen(fg, 6.0, Qt::CustomDashLine, Qt::RoundCap); pen.setDashPattern({ 2.2, 1.8 }); p.setPen(pen); p.drawLine(QPointF(12, 52), QPointF(52, 12)); return QIcon(pm); }
void DashedLineTool::process(QPainter& painter, const QPixmap& pixmap) { Q_UNUSED(pixmap) painter.save(); QPen pen(color(), size()); pen.setStyle(Qt::DashLine); pen.setCapStyle(Qt::RoundCap); painter.setPen(pen); painter.drawLine(points().first, points().second); painter.restore(); }
CaptureTool* DashedLineTool::copy(QObject* parent) { auto* c = new DashedLineTool(parent); copyParams(this, c); return c; }
