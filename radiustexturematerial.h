#pragma once

#include <QSGMaterial>
#include <QSGTexture>
#include <QVector2D>
#include <QVector4D>

class RadiusOpaqueTextureMaterialRhiShader : public QSGMaterialShader
{
public:
  RadiusOpaqueTextureMaterialRhiShader(int viewCount);

  bool updateUniformData(RenderState &state, QSGMaterial *newMaterial, QSGMaterial *oldMaterial) override;
  void updateSampledImage(RenderState &state, int binding, QSGTexture **texture, QSGMaterial *newMaterial, QSGMaterial *oldMaterial) override;
};

class RadiusTextureMaterialRhiShader : public RadiusOpaqueTextureMaterialRhiShader
{
public:
  RadiusTextureMaterialRhiShader(int viewCount);

  bool updateUniformData(RenderState &state, QSGMaterial *newMaterial, QSGMaterial *oldMaterial) override;
};

class RadiusOpaqueTextureMaterial : public QSGMaterial
{
public:
  RadiusOpaqueTextureMaterial();

  QSGMaterialType *type() const override;
  QSGMaterialShader *createShader(QSGRendererInterface::RenderMode renderMode) const override;
  int compare(const QSGMaterial *other) const override;

  void setTexture(QSGTexture *texture);
  QSGTexture *texture() const { return m_texture; }

  void setMipmapFiltering(QSGTexture::Filtering filteringType) { m_mipmap_filtering = filteringType; }
  QSGTexture::Filtering mipmapFiltering() const { return QSGTexture::Filtering(m_mipmap_filtering); }

  void setFiltering(QSGTexture::Filtering filteringType) { m_filtering = filteringType; }
  QSGTexture::Filtering filtering() const { return QSGTexture::Filtering(m_filtering); }

  void setHorizontalWrapMode(QSGTexture::WrapMode mode) { m_horizontal_wrap = mode; }
  QSGTexture::WrapMode horizontalWrapMode() const { return QSGTexture::WrapMode(m_horizontal_wrap); }

  void setVerticalWrapMode(QSGTexture::WrapMode mode) { m_vertical_wrap = mode; }
  QSGTexture::WrapMode verticalWrapMode() const { return QSGTexture::WrapMode(m_vertical_wrap); }

  void setAnisotropyLevel(QSGTexture::AnisotropyLevel level) { m_anisotropy_level = level; }
  QSGTexture::AnisotropyLevel anisotropyLevel() const { return QSGTexture::AnisotropyLevel(m_anisotropy_level); }

  // Item size (width, height) in logical pixels — written to UBO at offset 64.
  void setSize(const QVector2D &size) { m_size = size; }
  QVector2D size() const { return m_size; }

  // Per-corner radii: x=topLeft, y=topRight, z=bottomRight, w=bottomLeft
  // Written to UBO at offset 80.
  void setRadii(const QVector4D &radii) { m_radii = radii; }
  QVector4D radii() const { return m_radii; }

protected:
  QSGTexture *m_texture;
  QVector2D   m_size;
  QVector4D   m_radii;

  uint m_filtering: 2;
  uint m_mipmap_filtering: 2;
  uint m_horizontal_wrap : 1;
  uint m_vertical_wrap: 1;
  uint m_anisotropy_level : 3;
  uint m_reserved : 23;
};

class RadiusTextureMaterial : public RadiusOpaqueTextureMaterial
{
public:
  QSGMaterialType *type() const override;
  QSGMaterialShader *createShader(QSGRendererInterface::RenderMode renderMode) const override;
};
