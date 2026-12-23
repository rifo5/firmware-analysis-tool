# Firmware Analysis Tool

Firmware ve diğer ikili (binary) dosyaları çalıştırmadan inceleyen, C++17 ile yazılmış bir komut satırı aracı. Nesne yönelimli programlama projesi olarak geliştirildi ve harici kütüphane kullanmıyor.

<p align="center">
  <img src="docs/rapor.png" alt="Firmware Analysis Tool örnek analiz raporu" width="560">
</p>

## Özellikler

- **İmza tarama:** ELF, PE, ZIP, GZip, SquashFS, U-Boot, JFFS2 ve PNG dahil 15 imzayı dosyanın başında ve içinde arar
- **Metin çıkarma:** En az 4 karakterlik okunabilir metinleri bulur, ilk 100 tanesini rapora yazar
- **Entropi analizi:** Dosyanın geneli ve 256 baytlık bloklar için Shannon entropisini hesaplar, şifreli veya sıkıştırılmış olabilecek bölgeleri gösterir
- **Hash hesaplama:** Sıfırdan yazılmış MD5 ve SHA-256
- **Rapor:** Sonuçları ekrana basar, istenirse dosyaya kaydeder

## Derleme

C++17 destekleyen bir derleyici gerekir.

**Windows:** `build.bat`, g++ varsa onu, yoksa CMake ile Visual Studio 2022'yi kullanır.

```bat
build.bat
```

**CMake (3.14+):**

```bash
cmake -S . -B build
cmake --build build
```

## Kullanım

```bash
firmware_analysis <firmware_dosyasi> [rapor_dosyasi]
```

Örnek çıktıdan bir bölüm:

```text
  Signature Scanner
------------------------------------------------------
Header type: ELF Binary
Embedded files found: 2
  Offset 0x0000003c : JPEG Image
  Offset 0x00000042 : ZIP Archive
```

## Mimari

Her analiz, soyut `Analyzer` sınıfından türer. `FirmwareAnalysisTool` hepsini sırayla çalıştırır ve sonuçları `Report` içinde toplar.

```text
Analyzer (soyut)
├── SignatureScanner
├── StringExtractor
├── EntropyAnalyzer
└── HashCalculator
```

Yeni bir analiz eklemek için `Analyzer` sınıfından türeyen bir sınıf yazıp `FirmwareAnalysisTool` kurucusuna eklemek yeterlidir.

## Bilinen sınırlar

`MZ`, `BM` ve GZip gibi 2 baytlık imzalar rastgele verilerle de eşleşebilir. Gömülü dosya sonuçları kesin tespit değil, incelenecek aday olarak görülmelidir.

## Raporlar

- [Türkçe rapor (PDF)](Firmware_Analiz_Rapor_TR_.pdf)
- [English report (PDF)](Firmware_Analysis_Report_EN.pdf)

## Geliştirici

**Rıfat Talha Keşkek** · [@rifo5](https://github.com/rifo5)
