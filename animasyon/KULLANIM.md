# Animasyon modları

Kullanıcı 24 Aralık 2026'da beğendiği altı animasyonun görüntüsünü gönderdi ve "bu modları kullan, diğer gereksizleri kullanma" dedi. Yalnız bu altısı kullanılır; başka stil, paket ya da 3 boyutlu karakter eklenmez. `LISTE.jpg` nasıl göründüklerini, `mod/ornek/` çalışan ayarları gösterir.

| Mod | Ne zaman | Ayarlar |
|---|---|---|
| `para` | kazanç, borç, fiyat, birikim | baslik, adimlar [küçükten büyüğe], kupur (deste 100 banknot, yığın gerçek sayıdadır), simge |
| `telefon` | sipariş, mesaj, haber, ödeme | saat, tarih, bildirimler [[ad, metin, renk]] en çok 5, aralik |
| `dunya` | ülkeler, yayılma, gönderi | baslik, birim, merkez, hedefler [[ad, enlem, boylam]] 4-9, son, egim |
| `parca` | bir şeyin içi, bozulan parça | baslik, en, boy, katmanlar üstten alta [{ad, not, renk, tip: tus/levha/devre/izgara/cam, h, bozuk}] 3-6 |
| `harita` | yol, teslimat, kaçış, adres | hedef, bilgi, yol [[x,y]] köşeler, nehir |
| `hologram` | depo, dükkân, bina planı, eksik ya da tehlikeli yer | baslik, alan, bloklar [{x, y, w, d, h, ad, kirmizi, yuk, kay}] |

Hepsinde `mod`, `sure` ve isteğe bağlı `renk` var.

## Kullanım (4 saniyelik klip ~8 saniyede çizilir)
    cd depo && git sparse-checkout add '/animasyon/' && cd .. && bash depo/animasyon/kur.sh
    cd is && mkdir -p ani klip && cp -r ../depo/animasyon/mod/sayfa ani/siparis && cp ../depo/animasyon/mod/ornek/telefon.js ani/siparis/ayar.js   # ayarı hikâyeye göre yaz
    node ../depo/animasyon/cek.mjs ani/siparis klip/siparis.jpg 1 --an 1.4,3.3     # önce bak
    node ../depo/animasyon/cek.mjs ani/siparis klip/siparis.mp4 3.6

Filme koyma (`klip.h`): `m_klip(c,"siparis",u);` arka planı çizer. Üstüne Topkafa: x 205-230, y 1640, ölçek 1.12, altında `shadow`. Böyle durunca altyazı yüzüne binmez, animasyon da görünür. Topkafa her klipte tepki verir (şaşırır, gösterir, koşar, üzülür). Dar kart için `e_klip`.

## Kurallar
1. Topkafa hep `topkafa.h` içindeki 2 boyutlu çizimdir, hiçbir modda değiştirilmez.
2. **İş fikri videosunda** (kartta `isFikri`) 4-8 klip kullanılır; hikâyeye uyan modlar seçilir, aynı mod en çok 2 kez ve farklı içerikle. **Öteki klasik videoda** yalnız gereken yerde, en çok 3 klip. Hikâye modunda kullanılmaz.
3. Karar anı ve son soru setteki mekânda, Topkafa büyükken geçer.
4. Örnek ayarlar (simit siparişi) aynen kullanılmaz. Bütün yazılar Türkçe, kısa. Gerçek olay anlatılıyorsa sayı, şehir ve tutar kaynaktan gelir.
5. Klipteki sayı ile altyazı aynı şeyi söyler (altyazı "sekiz ülke" ise sayaç 8'de durur).
6. Önce kareye bak: saçma, boş ya da anlaşılmaz duruyorsa o sahneyi setten çiz.
7. Ses: her bildirim, yay ve deste için kısık bir efekt (`bip`, `tik`, `para`), bozulmada `sonme`.
8. Kullanılan modu kartın `mekan` alanına yaz ("oda 1, animasyon para"). `ayar.js` dosyalarını `kaynak/<ad>/` içine `ayar-<klip>.js` adıyla koy.
