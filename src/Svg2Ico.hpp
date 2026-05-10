#pragma once

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include <lunasvg.h>

namespace svg2ico
{
  constexpr std::uint16_t kIconType = 1;
  constexpr std::uint16_t kIconCount = 4;
  constexpr std::uint32_t kBitmapHeaderSize = 40;
  constexpr std::uint16_t kBitCount = 32;

#pragma pack(push, 1)
  struct IconDir
  {
    std::uint16_t reserved;
    std::uint16_t type;
    std::uint16_t count;
  };

  struct IconDirEntry
  {
    std::uint8_t width;
    std::uint8_t height;
    std::uint8_t colorCount;
    std::uint8_t reserved;
    std::uint16_t planes;
    std::uint16_t bitCount;
    std::uint32_t bytesInRes;
    std::uint32_t imageOffset;
  };

  struct BitmapInfoHeader
  {
    std::uint32_t size;
    std::int32_t width;
    std::int32_t height;
    std::uint16_t planes;
    std::uint16_t bitCount;
    std::uint32_t compression;
    std::uint32_t sizeImage;
    std::int32_t xPelsPerMeter;
    std::int32_t yPelsPerMeter;
    std::uint32_t clrUsed;
    std::uint32_t clrImportant;
  };
#pragma pack(pop)

  std::string ReadUtf8File(const std::filesystem::path &path)
  {
    std::ifstream stream(path, std::ios::binary);
    if (!stream)
    {
      return {};
    }

    return std::string(
        std::istreambuf_iterator<char>(stream),
        std::istreambuf_iterator<char>());
  }

  std::vector<std::uint8_t> BuildIconImage(lunasvg::Document &document, int size)
  {
    auto bitmap = document.renderToBitmap(size, size);
    if (bitmap.isNull())
    {
      return {};
    }

    const std::uint32_t xorStride = static_cast<std::uint32_t>(size) * 4u;
    const std::uint32_t andStride = ((static_cast<std::uint32_t>(size) + 31u) / 32u) * 4u;

    BitmapInfoHeader header{};
    header.size = kBitmapHeaderSize;
    header.width = size;
    header.height = size * 2;
    header.planes = 1;
    header.bitCount = kBitCount;
    header.sizeImage = xorStride * static_cast<std::uint32_t>(size) + andStride * static_cast<std::uint32_t>(size);

    std::vector<std::uint8_t> image(sizeof(BitmapInfoHeader) + header.sizeImage, 0);
    std::copy_n(
        reinterpret_cast<const std::uint8_t *>(&header),
        sizeof(BitmapInfoHeader),
        image.data());

    auto *dst = image.data() + sizeof(BitmapInfoHeader);
    const auto *src = bitmap.data();
    for (int y = 0; y < size; ++y)
    {
      auto *row = dst + static_cast<std::size_t>(size - 1 - y) * xorStride;
      for (int x = 0; x < size; ++x)
      {
        const auto srcOffset = static_cast<std::size_t>(y * size + x) * 4u;
        const auto dstOffset = static_cast<std::size_t>(x) * 4u;
        row[dstOffset + 0] = src[srcOffset + 2];
        row[dstOffset + 1] = src[srcOffset + 1];
        row[dstOffset + 2] = src[srcOffset + 0];
        row[dstOffset + 3] = src[srcOffset + 3];
      }
    }

    return image;
  }

  int ConvertSvgToIco(const std::filesystem::path &inputPath, const std::filesystem::path &outputPath)
  {
    const std::string svg = ReadUtf8File(inputPath);
    if (svg.empty())
    {
      std::cerr << "failed to read svg: " << inputPath.string() << '\n';
      return 1;
    }

    std::unique_ptr<lunasvg::Document> document = lunasvg::Document::loadFromData(svg);
    if (!document)
    {
      std::cerr << "failed to parse svg: " << inputPath.string() << '\n';
      return 1;
    }

    const std::vector<int> sizes{16, 32, 48, 256};
    std::vector<std::vector<std::uint8_t>> images;
    images.reserve(sizes.size());
    for (const int size : sizes)
    {
      auto image = BuildIconImage(*document, size);
      if (image.empty())
      {
        std::cerr << "failed to render size " << size << '\n';
        return 1;
      }

      images.push_back(std::move(image));
    }

    std::filesystem::create_directories(outputPath.parent_path());

    std::ofstream stream(outputPath, std::ios::binary);
    if (!stream)
    {
      std::cerr << "failed to open output: " << outputPath.string() << '\n';
      return 1;
    }

    const IconDir dir{0, kIconType, static_cast<std::uint16_t>(images.size())};
    stream.write(reinterpret_cast<const char *>(&dir), sizeof(dir));

    std::uint32_t imageOffset =
        static_cast<std::uint32_t>(sizeof(IconDir) + images.size() * sizeof(IconDirEntry));
    for (std::size_t i = 0; i < images.size(); ++i)
    {
      const int size = sizes[i];
      const auto &image = images[i];
      const IconDirEntry entry{
          static_cast<std::uint8_t>(size == 256 ? 0 : size),
          static_cast<std::uint8_t>(size == 256 ? 0 : size),
          0,
          0,
          1,
          kBitCount,
          static_cast<std::uint32_t>(image.size()),
          imageOffset};
      stream.write(reinterpret_cast<const char *>(&entry), sizeof(entry));
      imageOffset += static_cast<std::uint32_t>(image.size());
    }

    for (const auto &image : images)
    {
      stream.write(reinterpret_cast<const char *>(image.data()), static_cast<std::streamsize>(image.size()));
    }

    return stream.good() ? 0 : 1;
  }
}