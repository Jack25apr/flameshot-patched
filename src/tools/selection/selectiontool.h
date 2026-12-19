// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2017-2019 Alejandro Sirgo Rica & Contributors

#pragma once

#include "src/tools/abstracttwopointtool.h"

class SelectionTool : public AbstractTwoPointTool
{
    Q_OBJECT
public:
    void setDashed(bool dashed);
    bool isDashed() const;
    explicit SelectionTool(QObject* parent = nullptr);

    bool closeOnButtonPressed() const override;

    QIcon icon(const QColor& background, bool inEditor) const override;
    QString name() const override;
    QString description() const override;

    CaptureTool* copy(QObject* parent = nullptr) override;
    void process(QPainter& painter, const QPixmap& pixmap) override;
    void drawMoveWithAdjustment(const QPoint& p) override;
    void drawObjectSelection(QPainter& painter) override;
    void move(const QPoint& pos) override;
    void resizeLocal(const QPoint& worldDelta, bool keepCenter = true);
    void resizeWidthHeight(int deltaW, int deltaH, bool keepCenter = true);

    qreal rotationDeg() const { return m_rotationDeg; }
    void rotateAroundAnchor(qreal deltaDeg, bool useInitialCorner);
    void clearAnchorPivot() { m_hasAnchorPivot = false; }
    void setRotationDeg(qreal deg) { m_rotationDeg = deg; }

protected:
    CaptureTool::Type type() const override;

public slots:
    void pressed(CaptureContext& context) override;

private:
    qreal m_rotationDeg = 0.0;
    bool m_hasAnchorPivot = false;
    QPointF m_anchorPivot;
    QPoint m_lastMovePos;
    bool m_hasMoveAnchor = false;
    bool m_dashed{false};
};
