// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2017-2019 Alejandro Sirgo Rica & Contributors

#pragma once

#include "src/tools/abstracttwopointtool.h"
#include <QPainter>
#include <QPainterPath>

class ArrowTool : public AbstractTwoPointTool
{
public:
    void setDashed(bool dashed) { m_dashed = dashed; }
    bool isDashed() const { return m_dashed; }
private:
    bool m_dashed = false;
    Q_OBJECT
public:
    explicit ArrowTool(QObject* parent = nullptr);

    QIcon icon(const QColor& background, bool inEditor) const override;
    QString name() const override;
    QString description() const override;
    QRect boundingRect() const override;

    CaptureTool* copy(QObject* parent = nullptr) override;
    void process(QPainter& painter, const QPixmap& pixmap) override;

protected:
    void copyParams(const ArrowTool* from, ArrowTool* to);
    CaptureTool::Type type() const override;

public slots:
    void pressed(CaptureContext& context) override;

private:
    QPainterPath m_arrowPath;
};
