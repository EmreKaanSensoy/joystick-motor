# Joystick Kontrollü Çift Step Motor Sürücüsü

İki eksenli analog joystick ile iki step motorun bağımsız hız ve yön kontrolünü
sağlayan Arduino uygulaması. Joystick kolunun merkeze olan uzaklığı motor
hızına, yönü ise dönüş yönüne çevrilir — kolu az ittiğinde motor yavaş, sonuna
kadar ittiğinde en hızlı döner.

## Çalışma mantığı

**Ölü bölge filtresi.** Joystick serbest bırakıldığında analog okuma tam
merkezde durmaz, birkaç birim titrer. Bu titremenin motoru rastgele
tetiklemesini önlemek için 480–540 aralığı ölü bölge olarak tanımlandı; bu
aralıkta motorlara darbe gönderilmez.

**Darbe aralığı modülasyonu.** Hız, step sürücüsüne gönderilen darbeler
arasındaki süreyle ayarlanır. Joystick konumu `map()` ile 2500 µs (en yavaş) ile
400 µs (en hızlı) arasına doğrusal olarak ölçeklenir, böylece kademesiz hız
kontrolü elde edilir.

**Bloklamayan zamanlama.** `delay()` yerine `micros()` tabanlı karşılaştırma
kullanılır. İki motor birbirinden bağımsız zamanlayıcıya sahip olduğu için
farklı hızlarda eşzamanlı çalışabilir ve joystick okuması hiçbir noktada
kesintiye uğramaz.

**Telemetri.** Serial Monitor'e 200 ms aralıkla joystick değerleri ve motor
durumları yazdırılır. Yazdırma aralığı bilinçli olarak sınırlandırıldı; her
döngüde yazdırmak darbe üretimini yavaşlatıp motor hareketini bozuyordu.

## Donanım

| Bileşen | Adet |
| --- | --- |
| Arduino (Uno / Nano) | 1 |
| Step motor sürücüsü (PUL/DIR girişli, ör. TB6600, DM542) | 2 |
| Step motor | 2 |
| 2 eksenli analog joystick modülü | 1 |
| Motor besleme kaynağı | 1 |

## Pin bağlantıları

| İşlev | Arduino pini |
| --- | --- |
| Sürücü 1 — PUL | D2 |
| Sürücü 1 — DIR | D3 |
| Sürücü 2 — PUL | D5 |
| Sürücü 2 — DIR | D6 |
| Joystick Y ekseni (Motor 1) | A0 |
| Joystick X ekseni (Motor 2) | A1 |

## Ayarlanabilir parametreler

```cpp
const int merkezMin = 480;            // ölü bölge alt sınırı
const int merkezMax = 540;            // ölü bölge üst sınırı
const unsigned long minAralik = 400;  // en hızlı (µs)
const unsigned long maxAralik = 2500; // en yavaş (µs)
```

Motor titreyerek dönüyor veya adım kaçırıyorsa `minAralik` değerini artırın —
sürücü ve motor o hıza yetişemiyor demektir.

## Kullanım

1. `joystick-motor.ino` dosyasını Arduino IDE ile açın.
2. Kartı seçip yükleyin.
3. Serial Monitor'ü açın ve baud hızını **115200** olarak ayarlayın.
4. Joystick'i hareket ettirin; motor durumları ekranda görünecektir.

## Lisans

MIT
