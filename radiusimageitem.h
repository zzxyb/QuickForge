#pragma once

#include <private/qquickimagebase_p.h>

#include <QRectF>
#include <QSize>

class RadiusImageItemPrivate;
class RadiusImageItem : public QQuickImageBase
{
  Q_OBJECT
  Q_PROPERTY(FillMode fillMode READ fillMode WRITE setFillMode NOTIFY fillModeChanged FINAL)
  Q_PROPERTY(qreal paintedWidth READ paintedWidth NOTIFY paintedGeometryChanged FINAL)
  Q_PROPERTY(qreal paintedHeight READ paintedHeight NOTIFY paintedGeometryChanged FINAL)
  Q_PROPERTY(QSize sourceSize READ sourceSize WRITE setSourceSize RESET resetSourceSize NOTIFY sourceSizeChanged FINAL)
  Q_PROPERTY(qreal radius READ radius WRITE setRadius NOTIFY radiusChanged FINAL)
  Q_PROPERTY(qreal topLeftRadius READ topLeftRadius WRITE setTopLeftRadius NOTIFY topLeftRadiusChanged RESET resetTopLeftRadius FINAL)
  Q_PROPERTY(qreal topRightRadius READ topRightRadius WRITE setTopRightRadius NOTIFY topRightRadiusChanged RESET resetTopRightRadius FINAL)
  Q_PROPERTY(qreal bottomLeftRadius READ bottomLeftRadius WRITE setBottomLeftRadius NOTIFY bottomLeftRadiusChanged RESET resetBottomLeftRadius FINAL)
  Q_PROPERTY(qreal bottomRightRadius READ bottomRightRadius WRITE setBottomRightRadius NOTIFY bottomRightRadiusChanged RESET resetBottomRightRadius FINAL)
  QML_NAMED_ELEMENT(RadiusImage)

public:
  explicit RadiusImageItem(QQuickItem *parent = nullptr);
  ~RadiusImageItem() override;

  enum FillMode {
    Stretch,
    PreserveAspectFit,
    PreserveAspectCrop
  };
  Q_ENUM(FillMode)

  FillMode fillMode() const;
  void setFillMode(FillMode mode);

  qreal paintedWidth() const;
  qreal paintedHeight() const;

  qreal radius() const;
  void setRadius(qreal radius);

  qreal topLeftRadius() const;
  void setTopLeftRadius(qreal radius);
  void resetTopLeftRadius();
  qreal topRightRadius() const;
  void setTopRightRadius(qreal radius);
  void resetTopRightRadius();
  qreal bottomLeftRadius() const;
  void setBottomLeftRadius(qreal radius);
  void resetBottomLeftRadius();
  qreal bottomRightRadius() const;
  void setBottomRightRadius(qreal radius);
  void resetBottomRightRadius();

Q_SIGNALS:
  void fillModeChanged();
  void paintedGeometryChanged();
  void radiusChanged();
  void topLeftRadiusChanged();
  void topRightRadiusChanged();
  void bottomLeftRadiusChanged();
  void bottomRightRadiusChanged();

protected:
  void load() override;
  void pixmapChange() override;
  void geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry) override;
  QSGNode *updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *) override;

private:
  Q_DISABLE_COPY(RadiusImageItem)
  Q_DECLARE_PRIVATE(RadiusImageItem)
};
