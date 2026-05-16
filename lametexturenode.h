#pragma once

#include "lametexturematerial.h"

#include <QObject>
#include <QPointer>
#include <QSGGeometryNode>
#include <QSGSimpleTextureNode>
#include <QSGTextureProvider>

class LameTextureNode : public QSGGeometryNode
{
public:
  LameTextureNode();
  ~LameTextureNode() override;

  void setRect(const QRectF &rect);
  QRectF rect() const { return m_rect; }

  void setSourceRect(const QRectF &rect);
  QRectF sourceRect() const { return m_sourceRect; }

  void setTextureCoordinatesTransform(QSGSimpleTextureNode::TextureCoordinatesTransformMode mode);
  QSGSimpleTextureNode::TextureCoordinatesTransformMode textureCoordinatesTransform() const { return m_texCoordMode; }

  void setFiltering(QSGTexture::Filtering filtering);
  QSGTexture::Filtering filtering() const { return m_material.filtering(); }

  void setLameN(qreal n);
  qreal lameN() const { return m_n; }
  void setLameA(qreal a);
  qreal lameA() const { return m_a; }
  void setLameB(qreal b);
  qreal lameB() const { return m_b; }
  void setLameSmooth(qreal smooth);
  qreal lameSmooth() const { return m_smooth; }

  void setOwnsTexture(bool owns);
  bool ownsTexture() const { return m_ownsTexture; }

  void setTexture(QSGTexture *texture);
  QSGTexture *texture() const { return m_material.texture(); }

private:
  void updateGeometry();
  void syncLameToMaterial();

  QSGGeometry m_geometry;
  LameTextureMaterial m_material;
  QRectF m_rect;
  QRectF m_sourceRect;
  QSGSimpleTextureNode::TextureCoordinatesTransformMode m_texCoordMode = QSGSimpleTextureNode::NoTransform;
  qreal m_n = 4.0;
  qreal m_a = 0.5;
  qreal m_b = 0.5;
  qreal m_smooth = 1.0;
  bool m_ownsTexture = false;
};

class LameTextureProviderNode : public QObject, public LameTextureNode
{
  Q_OBJECT
public:
  LameTextureProviderNode();
  ~LameTextureProviderNode() override = default;

  void setTextureProvider(QSGTextureProvider *provider);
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
