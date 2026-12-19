// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2017-2019 Alejandro Sirgo Rica & Contributors

#include "selectiontool.h"
#include <QPainter>
#include <QTransform>

SelectionTool::SelectionTool(QObject* parent)
  : AbstractTwoPointTool(parent)
{
    m_supportsDiagonalAdj = true;
}

bool SelectionTool::closeOnButtonPressed() const
{
    return false;
}

QIcon SelectionTool::icon(const QColor& background, bool inEditor) const
{
    Q_UNUSED(inEditor)
    return QIcon(iconPath(background) + "square-outline.svg");
}
QString SelectionTool::name() const
{
    return tr("Rectangular Selection");
}

CaptureTool::Type SelectionTool::type() const
{
    return CaptureTool::TYPE_SELECTION;
}

QString SelectionTool::description() const
{
    return tr("Set Selection as the paint tool");
}

CaptureTool* SelectionTool::copy(QObject* parent)
{
    auto* tool = new SelectionTool(parent);
    copyParams(this, tool);
    tool->setRotationDeg(m_rotationDeg);
    tool->setDashed(m_dashed);
    return tool;
}

void SelectionTool::process(QPainter& painter, const QPixmap& pixmap)
{
    if (qFuzzyIsNull(m_rotationDeg)) {
        Q_UNUSED(pixmap)
        painter.setPen(
          QPen(color(), size(), m_dashed ? Qt::DashLine : Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin));
        painter.drawRect(QRect(points().first, points().second));
        return;
    }

    const QRectF rect = QRectF(points().first, points().second).normalized();
    const QPointF center = rect.center();

    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.translate(center);
    painter.rotate(m_rotationDeg);
    painter.translate(-center);

    Q_UNUSED(pixmap)
    painter.setPen(
      QPen(color(), size(), m_dashed ? Qt::DashLine : Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin));
    painter.drawRect(QRect(points().first, points().second));
    painter.restore();
}

void SelectionTool::move(const QPoint& pos)
{
    if (!m_hasMoveAnchor) {
        m_lastMovePos = pos;
        m_hasMoveAnchor = true;
        return;
    }
    const QPoint delta = pos - m_lastMovePos;
    m_lastMovePos = pos;
    AbstractTwoPointTool::move(points().first + delta);
}

void SelectionTool::resizeLocal(const QPoint& worldDelta, bool keepCenter)
{
    QTransform inv;
    inv.rotate(-m_rotationDeg);
    const QPointF localDelta = inv.map(QPointF(worldDelta));

    const QPoint p1 = points().first;
    const QPoint p2 = points().second;
    QPointF newP1 = p1;
    QPointF newP2 = p2;

    if (keepCenter) {
        const qreal dx = localDelta.x() * 0.5;
        const qreal dy = localDelta.y() * 0.5;
        newP1 = QPointF(p1.x() - dx, p1.y() - dy);
        newP2 = QPointF(p2.x() + dx, p2.y() + dy);
    } else {
        newP2 = QPointF(p2.x() + localDelta.x(), p2.y() + localDelta.y());
    }

    setPoints({newP1.toPoint(), newP2.toPoint()});
}

void SelectionTool::pressed(CaptureContext& context)
{
    Q_UNUSED(context)
}

void SelectionTool::drawObjectSelection(QPainter& painter)
{
    const QRect localRect = QRect(points().first, points().second).normalized();
    if (qFuzzyIsNull(m_rotationDeg)) {
        drawObjectSelectionRect(painter, localRect);
        return;
    }

    const QPointF center = QRectF(localRect).center();
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.translate(center);
    painter.rotate(m_rotationDeg);
    painter.translate(-center);
    drawObjectSelectionRect(painter, localRect);
    painter.restore();
}

void SelectionTool::setDashed(bool dashed)
{
    m_dashed = dashed;
}

bool SelectionTool::isDashed() const
{
    return m_dashed;
}

void SelectionTool::drawMoveWithAdjustment(const QPoint& p)
{
    const QPoint origin = points().first;
    const int dx = p.x() - origin.x();
    const int dy = p.y() - origin.y();
    const int side = qMax(qAbs(dx), qAbs(dy));
    const QPoint adjusted(
        origin.x() + (dx < 0 ? -side : side),
        origin.y() + (dy < 0 ? -side : side)
    );
    drawMove(adjusted);
}

void SelectionTool::rotateAroundAnchor(qreal deltaDeg, bool useInitialCorner)
{
    if (!useInitialCorner) {
        m_hasAnchorPivot = false;
        m_rotationDeg += deltaDeg;
        return;
    }

    const QRectF bounds = QRectF(points().first, points().second).normalized();
    if (!m_hasAnchorPivot) {
        m_anchorPivot = QPointF(points().first);
        m_hasAnchorPivot = true;
    }

    const QPointF oldCenter = bounds.center();
    QTransform rot;
    rot.translate(m_anchorPivot.x(), m_anchorPivot.y());
    rot.rotate(deltaDeg);
    rot.translate(-m_anchorPivot.x(), -m_anchorPivot.y());

    const QPointF newCenter = rot.map(oldCenter);
    const QPoint shift = (newCenter - oldCenter).toPoint();

    m_rotationDeg += deltaDeg;
    if (!shift.isNull()) {
        AbstractTwoPointTool::move(points().first + shift);
        m_lastMovePos += shift;
    }
}

void SelectionTool::resizeWidthHeight(int deltaW, int deltaH, bool keepCenter)
{
    QTransform rot;
    rot.rotate(m_rotationDeg);
    const QPointF worldDelta = rot.map(QPointF(deltaW, deltaH));
    resizeLocal(worldDelta.toPoint(), keepCenter);
}
