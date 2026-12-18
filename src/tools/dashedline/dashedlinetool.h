#pragma once
#include "src/tools/line/linetool.h"
class DashedLineTool : public LineTool {
  Q_OBJECT
public:
  explicit DashedLineTool(QObject* parent = nullptr);
  CaptureTool::Type type() const override { return CaptureTool::TYPE_DASHEDLINE; }
  QString name() const override { return tr("Dashed Line"); }
  QIcon icon(const QColor& mainColor, bool isDark) const override;
  void process(QPainter& painter, const QPixmap& pixmap) override;
  CaptureTool* copy(QObject* parent = nullptr) override;
};
