#pragma once

#include <private/qquickimagebase_p.h>

#include <QSize>

class LameImageItemPrivate;
class LameImageItem : public QQuickImageBase
{
  Q_OBJECT
  Q_PROPERTY(FillMode fillMode READ fillMode WRITE setFillMode NOTIFY fillModeChanged FINAL)
  Q_PROPERTY(QSize sourceSize READ sourceSize WRITE setSourceSize RESET resetSourceSize NOTIFY sourceSizeChanged FINAL)
  Q_PROPERTY(qreal lameN READ lameN WRITE setLameN NOTIFY lameNChanged FINAL)
  Q_PROPERTY(qreal lameA READ lameA WRITE setLameA NOTIFY lameAChanged FINAL)
  Q_PROPERTY(qreal lameB READ lameB WRITE setLameB NOTIFY lameBChanged FINAL)
  Q_PROPERTY(qreal lameSmooth READ lameSmooth WRITE setLameSmooth NOTIFY lameSmoothChanged FINAL)
  QML_NAMED_ELEMENT(LameImage)

public:
  explicit LameImageItem(QQuickItem *parent = nullptr);
  ~LameImageItem() override;

  enum FillMode {
    Stretch,
    PreserveAspectFit,
    PreserveAspectCrop
  };
  Q_ENUM(FillMode)

  FillMode fillMode() const;
  void setFillMode(FillMode mode);

  qreal lameN() const;
  void setLameN(qreal n);
  qreal lameA() const;
  void setLameA(qreal a);
  qreal lameB() const;
  void setLameB(qreal b);
  qreal lameSmooth() const;
  void setLameSmooth(qreal smooth);

Q_SIGNALS:
  void fillModeChanged();
  void lameNChanged();
  void lameAChanged();
  void lameBChanged();
  void lameSmoothChanged();

protected:
  void load() override;
  void pixmapChange() override;
  QSGNode *updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *) override;

private:
  Q_DISABLE_COPY(LameImageItem)
  Q_DECLARE_PRIVATE(LameImageItem)
};
