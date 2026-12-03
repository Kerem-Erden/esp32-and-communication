# Tekrar metinleri

Her dersin sonunda WhatsApp'a atılacak kısa tekrar metni.

## Gün 2

*Gün 2 – CAN neden var?*

• Araçtaki tüm ECU'lar 2 kabloya bağlı: CANH ve CANL
• Mesaj tabanlı: ID *içeriği* ve *önceliği* söyler, adres değildir. Herkes her şeyi duyar
• Multi-master: merkezi yönetici yok
• Çakışmada *küçük ID kazanır*, kaybedenin verisi bozulmaz, sonra tekrar dener
• Diferansiyel: gürültü iki kabloya eşit biner, fark değişmez
• Hata yönetimi *donanımda*: CRC, ACK, bit monitoring, bus-off
• UART: sadece 2 cihaz
• RS-485: çok cihaz + diferansiyel ama sadece fiziksel katman. Çakışma/hata yazılımda çözülür
• OBD soketi: pin 6 CANH, pin 14 CANL, 500k veya 250k

❓ Bit monitoring ile ACK farkı ne?

## Gün 3

*Gün 3 – Fiziksel katman*

• Recessive = 1 → kimse sürmez, CANH ≈ CANL ≈ 2,5 V, fark ≈ 0
• Dominant = 0 → transceiver sürer, CANH ≈ 3,5 V, CANL ≈ 1,5 V, fark ≈ 2 V
• 0 ile 1 çakışırsa hatta *0* görünür (sürülen, sürülmeyeni ezer)
• Arbitration ve ACK bu kurala dayanır
• ACK: gönderen ACK slot'unu 1 bırakır, doğru alan *alıcı* 0 basar
• 120 Ω × 2, hattın *uçlarına*:
  1) kablo empedansı ≈ 120 Ω → yansıma olmaz
  2) hattı hızla recessive'e geri çeker
• Enerji yokken CANH–CANL: 60 Ω doğru, 120 Ω tek direnç, ∞ direnç yok
• Masadaki arıza: CRX hep 1 → ESP32 kendi 0'ını göremez → bit hatası → TEC +8 → bus-off

❓ Hattın iki ucunda neden 120 Ω var, iki sebebi ne?

## Gün 4

*Gün 4 – CAN frame yapısı*

• SOF 1 → başlangıç, herkes saatini hizalar
• ID 11 → içerik + öncelik, arbitration burada
• RTR 1 → veri mi, istek mi (pratikte hep veri)
• IDE 1 → 0 = 11 bit, 1 = 29 bit (extended, kamyonlarda J1939)
• DLC 4 → kaç byte veri
• DATA 0–8 byte
• CRC 15+1 → hata kontrolü
• ACK 1+1 → alıcı slot'a 0 basar
• EOF 7 recessive → bitti
• SOF, CRC, ACK, EOF'u *donanım* ekler. Yazılım: ID, IDE, RTR, DLC, data
• `id` → uint32_t (29 bit sığsın)
• dlc ≠ data_length (CAN FD'de DLC bir kod)
• timestamp_us frame'de yok, yazılım ekler
• Padding: struct 24 byte, sıralama iyi olduğu için boşluk yok
• Proje 29 bitlik frame'leri *atar* → sınırlama
• 8 byte'tan uzun veri → ISO-TP

❓ Bit monitoring ile ACK farkı? (gönderen kendini kontrol eder / alıcı "aldım" der)

## Gün 5

*Gün 5 – Arbitration*

• Hat boşken iki düğüm aynı anda başlarsa yarış *ID bitlerinde* olur (SOF herkes için aynı)
• ID MSB'den başlayarak bit bit gönderilir, herkes kendi bitini geri okur
• İlk farklı bitte *0 gönderen kazanır* (dominant ezer)
• 1 gönderip hatta 0 gören susar, dinleyiciye döner
• Kazananın frame'i bozulmaz → *kayıpsız* arbitration
• Kaybeden, hat boşalınca tekrar dener
• Sonuç: *küçük ID = yüksek öncelik*
• Hat çok yoğunsa büyük ID hiç geçemeyebilir → *starvation*
• Aynı ID'yi iki düğüm göndermemeli → çakışma data'da bit hatası olur
• Proje: 0x7DF / 0x7E8 büyük ID → en düşük öncelik → araç trafiğini engellemez
• C: n'inci bit → `(x >> n) & 1`, set → `x |= 1u << n`, temizle → `x &= ~(1u << n)`

❓ 0x0A0 ile 0x0C0 yarışırsa kim kazanır, hangi bitte belli olur? (simülatörde dene)
