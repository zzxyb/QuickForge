#pragma once

#include <QSGMaterial>
#include <QSGTexture>
#include <QVector4D>

class LameTextureMaterialRhiShader : public QSGMaterialShader
{
public:
  LameTextureMaterialRhiShader(int viewCount);

  bool updateUniformData(RenderState &state, QSGMaterial *newMaterial, QSGMaterial *oldMaterial) override;
  void updateSampledImage(RenderState &state, int binding, QSGTexture **texture, QSGMaterial *newMaterial, QSGMaterial *oldMaterial) override;
};

class LameTextureMaterial : public QSGMaterial
{
public:
  LameTextureMaterial();

  QSGMaterialType *type() const override;
  QSGMaterialShader *createShader(QSGRendererInterface::RenderMode renderMode) const override;
  int compare(const QSGMaterial *other) const override;

  void setTexture(QSGTexture *texture);
  QSGTexture *texture() const { return m_texture; }

  void setFiltering(QSGTexture::Filtering filteringType) { m_filtering = filteringType; }
  QSGTexture::Filtering filtering() const { return QSGTexture::Filtering(m_filtering); }

  void setMipmapFiltering(QSGTexture::Filtering filteringType) { m_mipmap_filtering = filteringType; }
  QSGTexture::Filtering mipmapFiltering() const { return QSGTexture::Filtering(m_mipmap_filtering); }

  void setLame(const QVector4D &lame) { m_lame = lame; }
  QVector4D lame() const { return m_lame; }

private:
  QSGTexture *m_texture = nullptr;
  QVector4D m_lame;
  uint m_filtering : 2;
  uint m_mipmap_filtering : 2;
  uint m_reserved : 28;
};
