# Akıllı Lojistik ve Kargo Optimizasyon Sistemi

Kargoları sıralayan, arayan, önceliğe göre işleyen ve araç kapasitesine göre seçen, menülü bir C konsol programı. Bütün algoritmalar hazır kütüphane kullanılmadan yazılmıştır.

Gazi Üniversitesi, BMT317 Algoritmalar dersi çalışması.

## Özellikler

- **Sıralama:** Bubble, Selection, Insertion, Merge, Quick (median-of-3), Heap
- **Arama:** Linear, Binary, Jump, Exponential, Interpolation
- **Öncelik kuyruğu:** Max-heap; eşit öncelikte küçük ID önce çıkar
- **Yük seçimi:** Fractional Knapsack (greedy) ve 0/1 Knapsack (dinamik programlama)
- **Performans testi:** Sıralamalar rastgele, artan ve ters veride, 100, 1.000 ve 10.000 kargoyla ölçülür

## Örnek: Greedy ve DP farkı

10 kargoluk örnek veri setinde elde edilen gelir (TL):

| Kapasite | Fractional | 0/1 DP | Basit greedy 0/1 |
|---:|---:|---:|---:|
| 20 kg | 1.200,00 | 1.100 | 950 |
| 50 kg | 2.700,00 | 2.700 | 2.700 |
| 75 kg | 3.872,22 | 3.700 | 3.650 |

Kargolar bölünemiyorsa greedy her zaman en iyi sonucu vermez; DP verir.

## Derleme ve çalıştırma

```
gcc main.c -o kargo -lm
./kargo
```

Windows'ta `kargo.exe` ile çalıştırın.

## Geliştiren

Kerem Aykut
