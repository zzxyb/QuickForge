#pragma once

#include "radiustexturematerial.h"

#include <QObject>
#include <QPointer>
#include <QSGGeometryNode>
#include <QSGSimpleTextureNode>
#include <QSGTextureMaterial>
#include <QSGTextureProvider>

class RadiusTextureNode : public QSGGeometryNode
{
public:
  RadiusTextureNode();
  ~RadiusTextureNode() override;

  void setRect(const QRectF &rect);
  inline void setRect(qreal x, qreal y, qreal w, qreal h) { setRect(QRectF(x, y, w, h)); }
  QRectF rect() const;

  void setSourceRect(const QRectF &r);
  inline void setSourceRect(qreal x, qreal y, qreal w, qreal h) { setSourceRect(QRectF(x, y, w, h)); }
  QRectF sourceRect() const;

  void setFiltering(QSGTexture::Filtering filtering);
  QSGTexture::Filtering filtering() const;

  void setTextureCoordinatesTransform(QSGSimpleTextureNode::TextureCoordinatesTransformMode mode);
  QSGSimpleTextureNode::TextureCoordinatesTransformMode textureCoordinatesTransform() const;

  void setRadius(qreal radius);
  void setTopLeftRadius(qreal radius);
  void setTopRightRadius(qreal radius);
  void setBottomLeftRadius(qreal radius);
  void setBottomRightRadius(qreal radius);

  void setTexture(QSGTexture *texture);
  QSGTexture *texture() const;

protected:
  void setOwnsTexture(bool owns);
  bool ownsTexture() const;

  void updateMaterialAntialiasing();
  void setMaterialTexture(QSGTexture *texture);
  bool updateMaterialBlending();
  void updateGeometry();
  void updateTexturedRadiusGeometry(const QRectF &rect, const QRectF &textureRect);

private:
  // Recompute per-corner radii (honouring fallback to m_radius) and push
  // them into both materials.
  void syncRadiiToMaterials();
  // Push the current rect size into both materials.
  void syncSizeToMaterials(const QRectF &r);

private:
  QSGGeometry m_geometry;

  RadiusOpaqueTextureMaterial m_opaquematerial;
  RadiusTextureMaterial m_material;

  float m_radius = 0.0f;
  // Negative value means "fall back to m_radius" for that corner.
  float m_topLeftRadius = -1.0f;
  float m_topRightRadius = -1.0f;
  float m_bottomLeftRadius = -1.0f;
  float m_bottomRightRadius = -1.0f;

  QRectF m_rect;

  QRectF m_sourceRect;
  QSGSimpleTextureNode::TextureCoordinatesTransformMode m_texCoordMode;
  uint m_isAtlasTexture : 1;
  uint m_ownsTexture : 1;
};

class RadiusTextureProviderNode : public QObject, public RadiusTextureNode
{
  Q_OBJECT
public:
  RadiusTextureProviderNode();
  ~RadiusTextureProviderNode() override = default;

  void setTextureProvider(QSGTextureProvider *p);
  void setSourceOffset(const QPointF &pos);
  void setSourceSizeScale(qreal vScale, qreal hScale);

private Q_SLOTS:
  void handleTextureChange();

private:
  void updateSourceRect();

  QPointer<QSGTextureProvider> m_provider;
  QPointF m_pos;
  qreal m_vScale = 1.0;
  qreal m_hScale = 1.0;
};
