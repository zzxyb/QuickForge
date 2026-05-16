#pragma once

#include <QPointF>
#include <QQuickItem>
#include <QRectF>

class LameEffectItemPrivate;
class LameEffectItem : public QQuickItem
{
  Q_OBJECT
  Q_PROPERTY(qreal lameN READ lameN WRITE setLameN NOTIFY lameNChanged FINAL)
  Q_PROPERTY(qreal lameA READ lameA WRITE setLameA NOTIFY lameAChanged FINAL)
  Q_PROPERTY(qreal lameB READ lameB WRITE setLameB NOTIFY lameBChanged FINAL)
  Q_PROPERTY(qreal lameSmooth READ lameSmooth WRITE setLameSmooth NOTIFY lameSmoothChanged FINAL)
  Q_PROPERTY(QQuickItem *sourceItem READ sourceItem WRITE setSourceItem NOTIFY sourceItemChanged FINAL)
  Q_PROPERTY(bool hideSource READ hideSource WRITE setHideSource NOTIFY hideSourceChanged FINAL)
  Q_PROPERTY(QPointF sourceOffset READ sourceOffset WRITE setSourceOffset NOTIFY sourceOffsetChanged FINAL)
  Q_PROPERTY(qreal sourceWidthScale READ sourceWidthScale WRITE setSourceWidthScale NOTIFY sourceWidthScaleChanged FINAL)
  Q_PROPERTY(qreal sourceHeightScale READ sourceHeightScale WRITE setSourceHeightScale NOTIFY sourceHeightScaleChanged FINAL)
  Q_PROPERTY(QRectF renderRect READ renderRect WRITE setRenderRect RESET resetRenderRect NOTIFY renderRectChanged FINAL)
  QML_NAMED_ELEMENT(LameEffect)

public:
  explicit LameEffectItem(QQuickItem *parent = nullptr);
  ~LameEffectItem() override;

  qreal lameN() const;
  void setLameN(qreal n);
  qreal lameA() const;
  void setLameA(qreal a);
  qreal lameB() const;
  void setLameB(qreal b);
  qreal lameSmooth() const;
  void setLameSmooth(qreal smooth);

  QQuickItem *sourceItem() const;
  void setSourceItem(QQuickItem *item);

  bool hideSource() const;
  void setHideSource(bool hide);

  QPointF sourceOffset() const;
  void setSourceOffset(const QPointF &offset);

  qreal sourceWidthScale() const;
  void setSourceWidthScale(qreal scale);

  qreal sourceHeightScale() const;
  void setSourceHeightScale(qreal scale);

  QRectF renderRect() const;
  void setRenderRect(const QRectF &rect);
  void resetRenderRect();

Q_SIGNALS:
  void lameNChanged();
  void lameAChanged();
  void lameBChanged();
  void lameSmoothChanged();
  void sourceItemChanged();
  void hideSourceChanged();
  void sourceOffsetChanged();
  void sourceWidthScaleChanged();
  void sourceHeightScaleChanged();
  void renderRectChanged();

private Q_SLOTS:
  void sourceItemDestroyed(QObject *item);

protected:
  QSGNode *updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *) override;
  void itemChange(ItemChange change, const ItemChangeData &value) override;

private:
  Q_DISABLE_COPY(LameEffectItem)
  Q_DECLARE_PRIVATE(LameEffectItem)
};
