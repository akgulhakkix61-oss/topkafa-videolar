# HIZLI MERAK (kartta `hizli` alanı varsa)
Bu tarz YALNIZ `hizli` kartlarında geçerlidir, öteki türlere taşınmaz. Buradan çıkan ders ortak havuza değil, `kutuphane/hizli-<ad>` kaydına `mod: "hizli"` ile yazılır. Öteki türlerin dersleri de burada kullanılmaz.
Kurgu hazır gelir. Araştırma, yeni fikir ve kanal analizi YAPILMAZ: kart alınınca `stage: 2`, doğrudan sahne ve animasyon. Bu belge YAPIM.md ve SEN.md ile çelişirse kazanır. Kartta `isFikri` da doludur; bu yalnız kurgunun hazır olduğunu söyler, iş fikri videosunun animasyon kütüphanesi kuralı burada uygulanmaz. Kapak `"tur":"tek"` düzenindedir. Çalışan örnek: `kaynak/hizli-merak-pirinc/`.
Tarz, kullanıcının 24 Aralık 2026'da verdiği @turkluther ve @saniyeoriginal kısa videolarının ölçümünden çıktı. Yalnız düzen örnek alınır; cümle, görüntü, espri kopyalanmaz.

## Ölçülen ritim
- Konuşma saniyede 17-23 harf, 3 kelimeden çok. Cümleler arası boşluk 0,1 sn; yalnız ters köşeden önce 0,3 sn.
- Örneklerde yaklaşık 1,3 saniyede bir bakıldığında görüntü çoğu kez değişmişti. Hedef: ortalama 1,2 sn, en uzun görsel 3 sn; uzun duranın içinde en az iki yeni şey olur.
- Görsel, söylenen kelimenin KENDİSİDİR ("24 saat" denince saat, "kedi kumu" denince kedi). Kelimeyle aynı anda gelir.

## Akış
1. 0-2 sn: olay başlar ("Telefonun suya düştü!"). Selam, tanıtım yok.
2. 2-6 sn: herkesin bildiği iddia ve soru ("Peki gerçekten işe yarıyor mu?").
3. Tek bir deney ya da düzen kurulur, adım adım büyür. Sonuçlar birer birer açılır, cevap saklanır.
4. İlk sonuç (beklenen bozulur), hemen ardından "Ama asıl şaşırtan bu değil."
5. Ters köşe, sonra izleyicinin işine yarayan 3-5 kısa emir.
6. Şakalı son; son cümle ilk sahneye bağlanır. "Takip et" denmez.

## Yapım
1. `satir.json`: 18-24 satır, 60 saniye için 1150-1250 harf. `bos` 0.08-0.18, ters köşeden önce 0.25-0.35. İşaretler: fast storyteller, rapid listing, shocked, deadpan.
2. Ses SEN.md 2-3. adımlardaki gibi BİR kez üretilir ve dökülür. Sonra `python3 hizli.py 1.18`: boşlukları keser, hızlandırır; `zaman.h` içinde her kelimenin saniyesi `KT[i]` olur. SURE 60'ın altındaysa hızı düşür (en az 1.0).
3. `film.c`: `#include "hizli.h"`. `V[]` listesine 40-55 vuruş: {kelime sırası, zemin renkleri}. Art arda aynı renk ve aynı giriş yönü yok. Ana nesne beyaz kenarlı çıkartma (`cik_ac`/`cik_kapat`), ekranın ortasında, y 300-1250.
4. Topkafa 6-9 vuruşta tepki verir; görünümü değişmez. Kalanı nesnedir.
5. `bash kare.sh` ile HER vuruşun karesine bak: ters duran, yazıyı kapatan, anlaşılmayan görsel düzeltilir.
6. `olay.json`, sonra `bash bitir-hizli.sh cikti-sesli.mp4 cikti-sessiz.mp4` (zaman sınırı 10 dakika).
Altyazı 2-4 kelimelik parçalar halinde, söylenen kelime sarı. Kaynaklar YouTube açıklamasının sonuna yazılır.

## Doğruluk
`hizli.bilgi` dışında bilgi eklenmez. Yapılmamış deney "denedim" diye anlatılmaz, deneyi kimin yaptığı söylenir. Kaynağı kendiyle çelişen sayı söylenmez. Marka adı ve logosu geçmez.
