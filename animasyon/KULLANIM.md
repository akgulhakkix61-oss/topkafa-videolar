# Animasyon kütüphanesi (yalnız klasik videolar)

Kullanıcının 23 Aralık 2026'da verdiği dört paket. Klasik videonun bir sahnesinde ihtiyaç olunca buradan klip üretilir, `film.c` içine konur. Zorunlu değildir: sahneyi güçlendirmiyorsa kullanma. Hikâye modunda kullanılmaz.

Önce `LISTE.jpg` resmine bak: her stilin bir karesi, adı ve hızı orada. Süreler 5 saniyelik klip içindir ve ölçülmüştür. Yeşil: rahat kullan. Sarı: bir tane, kısa. Kırmızı: yalnız 1 saniyelik klip ya da tek kare. Listedeki resimler paketin örneğidir, videoda aynısı çizilmez.

## Önce bunlar
- **3 boyutlu Topkafa** (`sahne/skills/topkafa3d/SKILL.md`): kullanıcının beğendiği görünüm. İş fikri videolarının ana stili, öteki klasik videolarda da kullanılabilir.
- **Beğeni kapısı:** her stilde önce kare al, bak. Saçma, bozuk ya da zayıf görünüyorsa kullanma.

## Ne zaman
| Anlatılan şey | Stil |
|---|---|
| Yolculuk, kaçış, takip, yer | sahne `map-route`, cizim `sehir-rotasi` |
| Artan ya da azalan gerçek sayı | sahne `graph`, tarif `tepe`, cizim `sayi-grafigi` |
| Bir şeyin içi, gizli mekanizma | sahne `breakdown`, tarif `hologram`, cizim `parcalarina-ayir` |
| Kanıt, dosya, soruşturma | cizim `kanit-masasi`, `gazete-haberi` |
| Geçmiş, eski olay | cizim `70-silent-film`, `71-newsreel`, `28-woodcut`, `29-engraving`, `zaman-cizelgesi` |
| Masal, efsane, hayal | cizim `27-shadow-puppet`, `25-paper-pop-up`, `33-ukiyo-e`, `murekkep-manzara` |
| Karar, seçim, zincirleme sonuç | sahne `dan-koe`, `minimalistic-graphics` |
| Uzay, ölçek | sahne `kurzgesagt`, tarif `karadelik` |
| Gece, gerilim, geri sayım | tarif `neon` |
| Çarpan tek söz | tarif `parcacik` |
| Oyun dünyası, komik abartı | sahne `ps2`, `sims`, `roblox`, `minecraft`, cizim `64-pixel-art-rpg` |
| "Şöyle olsaydı" açıklaması | sahne `stick-figure`, `zach-d-films` |

## Kurallar
1. **En çok 3 klip**, her biri 2-5 saniye (iş fikri videolarında en çok 6 klip, toplam 18-24 saniye, YAPIM.md'deki kurala göre). Videonun çoğu Topkafa'nın kendi dünyasında geçer; stil yalnız o sahneye girer.
2. **Hazır örnek hikâye aynen kullanılmaz** (çaydanlık, araba kovalayan nine, lavlı sınıf, istasyondaki köpek, korsan, zırh). Stil kalır, nesneler ve olay bu videonun hikâyesinden gelir. `map-route`, `graph`, `dan-koe`, `minimalistic-graphics` ve tarifler ayarla değişir, hemen kullanılabilir.
3. **Ekrandaki her yazı Türkçe.** `cizim` örneklerinde İngilizce yazı var: kopyada hepsini değiştir, karelerde denetle. Altyazıyı klip değil `film.c` çizer; kliplerin kendi altyazısını boş bırak.
4. Sayı, tarih, harita ve haber uydurulmaz; `gazete-haberi` ve `kanit-masasi` gerçek haber ya da belge gibi sunulmaz. Marka, oyun ve kanal adı ne ekranda ne metinlerde geçer.
5. Paketlerin sesi ve müziği kullanılmaz; ses `ses.py`, konuşma Emrullah.
6. Yüzün, altyazı yerinin (y 1300-1500) ve üst 200 pikselin önünü kapatma.

## Kurulum (yalnız gerekince, 1. aşamada karar ver)
    cd depo && git sparse-checkout add '/animasyon/' && cd ..
    bash depo/animasyon/kur.sh sahne     # sahne ve tarif için, ~5 sn
    bash depo/animasyon/kur.sh cizim     # 48 çizim stili için, ~40 sn
Başka paket kurulmaz, başka siteden bir şey indirilmez. `depo/animasyon` içindeki dosyaları değiştirme: kopyasını `is/ani/` içinde yap. Klipler `is/klip/<ad>.mp4` (ad yalnız a-z 0-9 -).

## 1. tarif (altı stil, hepsi hızlı: 5 sn klip ~20 sn)
`hologram`, `murekkep`, `karadelik`, `tepe`, `neon`, `parcacik`.

    mkdir -p ani klip && cp -r ../depo/animasyon/tarif/sayfa ani/pusula     # ayar.js dosyasını yaz
    node ../depo/animasyon/cek.mjs ani/pusula klip/pusula.jpg 1 --an 1,3    # önce bak
    node ../depo/animasyon/cek.mjs ani/pusula klip/pusula.mp4 5
`murekkep` için `cizim` listesine kendi çizgilerini, `hologram` için `parcalar` listesine kendi nesneni yaz (açıklama `ayar.js` ve `stiller.js` başında).

## 2. sahne (15 stil ve 3 boyutlu Topkafa)
    echo '{"destination":"Eski Liman","minutes":9,"distance":2.8}' > ani/rota.json
    python3 ../depo/animasyon/sahne/skills/map-route/build.py ani/rota.json --snap 1.5,3   # ani/rota.snaps/ içine bakmalık kare
    python3 ../depo/animasyon/sahne/skills/map-route/build.py ani/rota.json && cp ani/rota.mp4 klip/rota.mp4
Alanlar o stilin `SKILL.md` dosyasındaki "Spec" bölümünde (oradaki kurulum ve HyperFrames satırlarını atla). Yeni sahne: `template.html` dosyasını json'un yanına kopyala, `"template": "benim.html"` yaz.
- Ağır stilde başına `KARE=15` koy: yarı sürede çizer, video yine 30 karedir.
- `stick-figure`: `engine/template/web` klasörünü `ani/<ad>` olarak kopyala, `shots.js` dosyasını kendi sahnenle yaz, `cek.mjs` ile çek.
- `zach-d-films`: `engine` klasörünü kopyala, içine `ln -s <depo yolu>/animasyon/sahne/kit/node_modules node_modules`, `src/shots.js` yaz, `cek.mjs ... --en 720 --boy 1280` ile çek.
- `vox` ve `anthropic` ekran kartı olmadan çok yavaş: yalnız TEK KARE al (`--snap`), resim gibi kullan (`cp ... arka/<ad>.jpg && bash resim.sh <ad>`, `m_resim`), hareketi kamera versin.

## 3. cizim (48 stil, Remotion)
Liste `cizim/src/catalog.ts` (39 stil, 4:5) ve `cizim/src/reel/index.ts` (9 stil, dikey; renk ve hareket kuralları `cizim/kart/<stil>.md`).

    cp -r ../depo/animasyon/cizim ani/cizim && cd ani/cizim      # node_modules da gelir
    # stilin bileşenini src/films/<ad>.tsx olarak kopyala, nesneleri ve yazıları değiştir, src/films/index.ts içine ekle
    npx remotion still src/index.ts <ad> bak.jpg --frame=75 --scale=0.5 --image-format=jpeg
    npx remotion render src/index.ts <ad> ../../klip/<ad>.mp4 --concurrency=2
39 stilde olayın zamanı `src/story.ts` içindedir (girer, hazırlanır, asıl iş, sonuç büyür, çıkar, kalan iz): zamanı koru, çizilen nesneleri değiştir. 4:5 klip tam ekranda kenarlardan kırpılır; önemli şeyi ortadaki 760 piksele koy ya da `e_klip` ile kart olarak göster.

## Filme koyma (`klip.h`, iskelette hazır bağlı)
    m_klip(c,"pusula",u);                          /* tam ekran arka plan, kam_ac içinde */
    e_klip(c,"rota",u, 680,760, 560,760, 30, 3);   /* kart: merkez x,y, genişlik, yükseklik, köşe, açı */
Üstüne Topkafa'yı, `f_...` etkilerini ve altyazıyı her zamanki gibi çiz. Topkafa klibe tepki versin: baksın, göstersin, şaşırsın. Klip bitince son karede durur; sahneyi klipten uzun tutma. Tam ekran klipte de Topkafa'nın ayağı y 1690 civarında, ölçeği 1.4 olsun; aşağı kayarsa altyazı yüzüne biner. `cizim` klibinin ara yazılarını (`grep -n '<text'`) tek tek Türkçeleştir.

## Süre
Klip arka planda çizilirken `film.c` yaz. Klip işi toplam en çok 4 dakikadır (iş fikri videosunda 12) ve 2. aşamaya eklenir. Dolarsa bekleme: o sahneyi setten çiz. Klip üretilemezse video durmaz.
Kaynak saklanırken kullanılan `ayar.js`, json ya da `.tsx` dosyası da `kaynak/<ad>/` içine konur (klip mp4'ü konmaz). Kartın steps.2 notuna hangi stilin kullanıldığını yaz ("Pusula sahnesi hologram stiliyle çizildi.").

## Lisans
Dört paket MIT lisanslıdır, lisans dosyaları klasörlerindedir. Remotion 3 kişiye kadar ekiplerde ücretsizdir; panel ürün olarak satılırsa lisansına yeniden bakılmalı.
