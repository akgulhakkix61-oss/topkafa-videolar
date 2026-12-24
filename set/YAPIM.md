# Topkafa videosu yapım rehberi (hazır setli, hızlı yol)

Amaç: mekânı, eşyayı, hareketi ve sesi baştan yapmadan, vaktini hikâyeye ve komikliğe ayırmak. Kalite önce gelir; hız hazır parçalardan ve işleri birleştirmekten kazanılır.

## Kara liste (ilk iş, atlanamaz)
Paneldeki `rules` kayıtlarında `kara: true` olanlar, kullanıcının düşük puan verdiği işlerdeki yöntemlerdir. Bir daha kullanılmaz.
1. Fikirden önce hepsini oku. `ratings` içindeki `gelisim.yap` maddelerini de oku, bunlar istenenlerdir.
2. Sahne planı bitince planı kara listeyle madde madde karşılaştır. Benzeyen sahneyi, şakayı ya da sonu değiştir.
3. Önizleme karelerinde bir kez daha bak. Kara listedeki bir yöntem görünüyorsa render alma, düzelt.

## Önce türe bak
**Kartta `hizli` alanı varsa video HIZLI MERAK tarzındadır: `HIZLI.md` belgesini baştan sona oku, çelişkide o kazanır.** Kurgu hazırdır, doğrudan 2. aşamadan başlanır; kanal analizi, strateji taraması ve A/B seçim kartı yoktur (kullanıcı kuralı, 24 Aralık 2026).
**Hızlı merak ayrı tutulur (kullanıcı kuralı, 24 Aralık 2026).** Kartta `hizli` alanı YOKSA hızlı merakın hiçbir şeyi kullanılmaz: `HIZLI.md`, `hizli.py`, `hizli.h`, `bitir-hizli.sh`, hızlı konuşma ve saniyelik görsel ritmi. `mod: "hizli"` yazan `rules`, `examples`, `channels` ve `kutuphane` kayıtları ile `hizli` alanlı videoların `ratings`, izlenme sonuçları ve `kara` kuralları (`is` alanı o videoyu gösterir) okunmaz, ders sayılmaz. Tek istisna: kullanıcı kartın `ref` alanında o örneği kendisi seçtiyse yalnız o analiz kullanılır, anlatım yine kendi türünün rehberindeki gibidir.
**Klasik, Hikâye, Meslek ve İş fikri videoları SEN TARZINDA yapılır: `SEN.md` belgesini baştan sona oku** (kullanıcı kuralı, 24 Aralık 2026). Aşağıdaki "Altyazı ve duygu biçimi", "Konuşma metni" ve "Otomatik seslendirme" bölümleriyle çelişirse `SEN.md` kazanır.
Kartta `tur` "hikayeModu" ise video bu belgedeki çizim yoluyla DEĞİL, `hikaye/HIKAYE.md` ile yapılır; o belgeyi de baştan sona oku. Dizilerin bütün yeni bölümleri bu moda gelir. Öteki kartlar klasiktir. Kartta `arastirma` varsa meslek videosudur, `MESLEK.md` de okunur. Klasik videoda `topkafaai-senaryo` skill'i YÜKLENMEZ, `hikaye/` klasörü kullanılmaz (kullanıcı kuralı).

## 0. Analiz kapısı (her yeni videodan önce, atlanamaz)
Yalnız yeni üretimde geçerlidir; kullanıcının yüklediği (own) ve sesi değişen (linkBekle) videolarda, bir de kurgusu hazır gelen videolarda (kartta `arastirma`, `isFikri` ya da `hizli`) TAMAMEN atla: kanal analizi beklenmez, doğrudan 2. aşamadan başlanır ("Hazır kurgu" bölümü). Panelden results/benzer, settings/benzerIs ve settings/benzerIzin kayıtlarını oku. Zaman için `date +%s000`.
- **Silinen kart** (`silindi` 0'dan büyük): Son silinenler'de bekliyor. Üretme, düzeltme, listelere ve sayılara katma. Üretim sürerken silinirse dur. Alanı sen değiştirme.
- **Diziler** `settings/diziler` belgesinde durur (liste > katmanlar `k` > video kimlikleri `v`). Devam bölümü üretirken aynı dizinin önceki bölümlerini oku, karakter ve olay sırası uysun. Yeni kartta `onceki` alanını doldur; diziye eklemeyi kullanıcı panelden yapar, belgeyi sen değiştirme.
- **Yenileme sürüyor** (benzerIs.at 15 dakikadan yeni, `bitti` ve `hata` yok): başlama. Kartı eski haline döndür (queued: true, stage: 0, runAt ve steps alanlarını sil, log: "Önce kanallar analiz ediliyor, bitince başlayacak.") ve o videoyu bırak. Analizi yapan, bitince üretimi yeniden başlatır.
- **Analiz yok ya da results/benzer.at 7 günden eski**: benzerIzin.at 60 dakikadan yeniyse (kullanıcı eldeki analizle başlat dedi) devam et. Değilse başlama: kartı aynı biçimde sıraya döndür, log: "Analiz eskimiş. Panelde Top Kafa bölümünden kanalları yenile."
- **Analiz taze**: devam et. Kanal derslerini (results/benzer.dersler), kendi kanalının strateji kılavuzunu ve Top Kafa kurallarını senaryodan ÖNCE oku, en az bir dersi kancada ya da başlıkta gerçekten kullan. settings/topkafa.acik false ise dersleri kullanma ama kapı yine geçerlidir.
- **Hafıza** (kullanıcının incelettiği videolar): panelden examples kayıtlarında status "done" olanların analysis alanını oku (why, hold, replay, moments, audience). İncelenen hesaplar için channels kayıtlarının summary, sections ve best alanlarını da oku; ders bir videodan ya da bir hesaptan gelebilir, toplam yine en çok bir derstir. Kartın `ref` alanı varsa önce o kayıt geçerlidir. Yoksa aynı `cat` konusundaki kayıtlardan, konu uymuyorsa hepsinden, bu fikre gerçekten uyan EN ÇOK BİR ders seç ve kancada, merak anında ya da sonda kullan. steps.1 notuna tek kısa cümleyle hangi dersin kullanıldığını yaz ("Hafızadan: büyük sayıyla açılış."). Ayrıca `ozel` kayıtlarında `tur` "kendi" olanları oku: bunlar kanalın kendi videolarıdır. `grup` "cok" ise `ders` tekrar edilecek şeydir, `grup` "az" ise kaçınılacak ya da değiştirilecek şeydir. `tur` "kanal" olanlardaki `esin` ve `ders` de kullanılabilir; `tur` "soru" olanları kullanma. Kendi videosundan gelen, fikre uyan ders öncekilerden önce gelir; `emin` "az" ise yalnız hafif bir ipucu say. Toplam yine en çok bir ders. Uyan ders yoksa zorlama, not da yazma. Yalnız NEDEN tuttuğu örnek alınır: sahne, söz, karakter, müzik ya da başlık kopyalanmaz. Linkleri açma, analizleri yeniden yapma, analiz metnini depoya koyma.
- Geçince karta `analizAt: <results/benzer.at>` yaz (kayıt yoksa yazma).

## Kurulum
Set bu depodadır (`set/` klasörü). Videolar inmeden yalnız seti almak için:

    git clone -q --depth 1 --filter=blob:none --no-checkout https://github.com/akgulhakkix61-oss/topkafa-videolar depo
    cd depo && git sparse-checkout set --no-cone '/set/' '/README.md' && git checkout -q main && cd ..
    mkdir is && cp -r depo/set/. is/ && cd is && cp iskelet.c film.c

Çalışmayı `is` klasöründe yap, `depo/set` içine dokunma. İçindekiler: `lib.h`, `topkafa.h`, `mekan.h`, `esya.h`, `hareket.h`, `ekler.h`, `resim.h`, `resim.sh`, `klip.h`, `altyazi.h`, `iskelet.c`, `ses.py`, `kare.sh`, `bitir.sh`, `kapak.py`, `kapak-koy.sh`, `banka/` (38 ses) ve örnek resimler. sfx aracını indirme, paket kurma (tek istisna: aşağıdaki "Animasyon kütüphanesi").
Başlarken `mekanlar.jpg`, `esyalar.jpg`, `hareketler.jpg`, `stil-1.jpg` resimlerine aynı adımda birlikte bak. Bu resimler neyin hazır olduğunu gösterir. Fonksiyonların ne aldığı başlık dosyalarındaki kısa açıklamalarda; `hareket.h` ile `iskelet.c` dosyalarını bütünüyle, `mekan.h`, `esya.h` ve `ekler.h` için yalnız `grep -B1 '^static void [mef]_'` çıktısını oku.

## Hızlı çalışma
- Birbirini beklemeyen işleri aynı adımda yap: dosyaları okumak, resimlere bakmak, panel kayıtlarını okumak.
- `film.c` dosyasını tek seferde, bütün sahneleriyle yaz. Sonra `kare.sh` ile bak, eksikleri toplu düzelt. En çok iki düzeltme turu; ama bozuk, anlaşılmaz ya da stil karelerinden zayıf bir sahne varsa düzeltmeden geçme.
- Başlık, açıklama, etiket ve üç uygulamanın metnini `bitir.sh` çalışırken ya da ondan önce yaz.
- Bitmiş mp4 de aynı `depo` klasöründen gönderilir: dosyayı köke koy, `git add --sparse <ad>.mp4`.
- Aşama işaretleri yine sırayla ve yaptıkça yazılır, her birinde `date +%s000` yeniden çalıştırılır.

## Süre sınırları (kullanıcı belirledi)
Her aşamanın en uzun süresi, dakika: 1 fikir ve sahne planı 1.5 (linkten hikâyede 5) | 2 sahne ve animasyon 3 | 3 önizleme 1 | 4 referansla kıyas 1 (kartta `ref` yoksa bu aşama hiç yapılmaz, 3'ten 5'e geç, steps.4 yazma) | 5 ses efektleri 1 | 6 render 1 | 7 kapak ve paylaşım metinleri 1. Toplam en çok 9.5 dakika, `ref` yoksa 8.5.
- Aşama başında saate bak. Süre dolmak üzereyse yeni süsleme ekleme, elindekini bitirip sonraki aşamaya geç. Erken bittiyse bekleme.
- Süreyi tutturmak için: 1. aşamada uzun plan yazma, her sahneye tek satır yeter. 2. aşamada `film.c` tek seferde yazılır. 7. aşamadaki metinleri 6. aşama çalışırken yaz.
- Sınır hız içindir, bozuk iş için değildir: kesilen yazı, yanlış kol, anlaşılmayan son sahne ya da sessiz video süre dolsa da düzeltilir. Bunu not alanında kısaca söyle.
- `ref` yoksa kareleri 3. aşamada denetle ve orada düzelt.
- 20 saniyeden uzun videoda 2. ve 6. aşama en çok yarısı kadar uzayabilir. 60 saniyeden uzun videoda 6. aşama 3 dakikaya kadar sürebilir.

## Strateji kılavuzu: önce geçmişten ders al (her yeni videoda, 1. aşamadan hemen sonra, sahne planından ÖNCE)
İki akış birbirinden ayrıdır. Kullanıcı panelde yalnız yayın takvimini görür. Buradaki analizler yalnız üretim içindir: kartın görünen alanlarına (log, steps notu, difference, description), activity kayıtlarına ya da sohbete sayı, tablo, analiz dökümü yazma. Görünen notta yalnız "Geçmiş videoların dersleri senaryoya eklendi." de. Bu veriler özeldir, depoya ASLA konmaz.
1. **Tara.** results/hesap-instagram, hesap-tiktok, hesap-youtube (`vids`: v izlenme, w ortalama izlenen saniye, k ilk 3 saniyeyi geçenlerin yüzdesi, l m h s etkileşim, on tarih), tutunma (durum "yeni" olan ekran görüntüleri) ve kutuphane kayıtlarını oku. Yalnız yeni ya da izlenmesi son bakıştan beri en az iki katına çıkmış videoları analiz et (kutuphane/bakilan belgesi: {<url>: {v, at}}). 48 saatten yeni videonun düşük sayısı ders değildir. null, veri gelmedi demektir, sıfır değildir. Bir seferde en çok 3 video.
2. **Eşleştir.** Panelde yapılmış videonun mp4'ünü, `konusma` (altyazı, saniye, ses tonu) ve `kaynak` kayıtlarını kullan. Kareler: ilk 3 saniyede saniyede 2, sonrasında 2 saniyede 1, artı her sahne değişiminin karesi; hepsini zaman etiketiyle tek resimde topla. Anlatım hızı = altyazı karakteri / saniye. Dosyası bizde olmayan videoda yalnız başlık ve sayılar kullanılır, kare görmüş gibi yazma. Tutunma görüntüsü varsa eksenleri oku, eğriyi {sn, yüzde} listesine çevir; okunamıyorsa tutunma kaydına durum "okunamadi" yaz, tahmin etme.
3. **Sor.** En sert düşüş ve en yüksek sıçrama anı için: Neden izlendi, neden terk edildi? Sırayla bak: kanca başlıkla aynı şeyi mi vaat ediyor, tempo (kaç saniyede bir yeni olay), görsel çeşitlilik (geçiş hızı, mekân sayısı), anlatım (ton, hız, söz-görüntü uyumu). Eğri yoksa an uydurma; yalnız ilk 3 saniye ve ortalama süre üzerinden konuş. Bunlar olasılıktır, kaydı da öyle yaz.
4. **İşle.** kutuphane/<kısa-ad>: {tur: "kanca|tempo|gorsel|anlatim|baslik|son", kural (tek cümle, uygulanabilir), sonuc: "yarar|zarar", neden, kanit: [{url, olcu, deger}], sayi (farklı video sayısı), guc: sayi >= 3 ise "guclu", değilse "zayif", at}. Aynı ders varsa yenisini açma, kanıt ekle. Sonraki video tersini gösterirse `karsi` sayısını artır; karsi >= sayi olursa guc "gecersiz". İşlenen tutunma kaydına durum "islendi" yaz.
5. **Senaryoya ekle (zorunlu kural seti).** Konuya uyan en çok 7 kuralı seç: önce "guclu", sonra "zayif"; "gecersiz" kullanılmaz. Seçilenlerin HEPSİ bu videoda uygulanır. Çelişirlerse güçlü olan kazanır. Kartın `kilavuz` alanına yaz: [{kural, nasil (hangi sahnede, kaçıncı saniyede), guc}]. Panel bu alanı göstermez. Kullanıcının seçtiği fikir, süre, referans kopyalamama ve güvenlik kuralları her zaman kılavuzdan önce gelir. Kütüphane boşsa atla.
6. **Denetle.** 3. aşamada karelere bakarken her kuralın gerçekten uygulandığını kontrol et, uygulanmayanı düzelt.
Süre: bu iş en çok 3 dakika sürer ve 1. aşamanın süresine eklenir. Dolarsa kalan videoyu sonraki sefere bırak. Düzeltme isteğinde (`duzeltme`) ve kurgusu hazır videoda (`arastirma` ya da `isFikri`) bu bölüm atlanır.

## Top Kafa algoritması (marka ve hikâye motoru)
Panelde settings/topkafa kaydını oku. `acik` false ise bu bölümü atla; kayıt yoksa ya da true ise uygula. Kartın `algoritma` alanına {profil: "top_kafa_v1", tur, dongu} yaz (dongu: son sahnenin açılışa nasıl bağlandığı, tek cümle).
- **Ana fikir: "Sıradan insanlar, zor kararlar".** Tarih, gizem, gündelik hikâye ve "Zor karar" videolarında zorunlu: sıradan biri (Topkafa ya da sade bir çizgi karakter) bir yol ayrımında kalır, karar verir, sonucu görülür. İzleyici ilk 3 saniyede seçimi anlamalı ve "Ben olsam ne yapardım?" diye düşünmeli. Seçenekler görüntüde açık olsun (iki kapı, iki yol, iki kişi gibi). Gerçek tarihte olmayan bir karar ya da söz uydurma.
- Komik, futbol ve yapay zekâ videoları karar hikâyesine zorlanmaz; kullanıcının seçtiği fikir değişmez. Bunlarda yalnız döngü ve uygulama kuralları geçerlidir.
- **Döngü (her videoda).** Dört adım: kanca (0-3 sn), gerilim, karar ya da dönüm, sürpriz. Son kare ilk kareye mekân, duruş ve ışıkla bağlanır; son altyazı ilk altyazıya anlamca akar. Açılışa küçük bir ipucu koy, final onu yeni anlamıyla gösterir. Döngü hikâyeyi bozuyorsa anlaşılır son önce gelir. 3. aşamada ilk ve son kareyi yan yana koyup denetle.
- **Tempo.** Kısa videoda 1.5-2.5 saniyede bir yeni olay; 45 saniyeden uzun videoda sakin bölümler en çok 5 saniye sürer.
- **Görsel imza.** Açılış karesinde ve iki kapakta Topkafa'nın yüzü büyük ve net, arka planla güçlü kontrast. Duyguyu yüz, el ve ışık anlatır.
- **Metinler.** YouTube: kısa, merak uyandıran, aranabilir başlık. Instagram: kaydetmeye ve arkadaşına göndermeye değer özet, tek net istek. TikTok: tartışma başlatan açık uçlu soru. Videoda olmayan şey vaat edilmez.
- Öncelik: güvenlik ve doğruluk, kullanıcının fikri ve süresi, strateji kılavuzunun güçlü dersleri, sonra bu bölüm.
- **Benzer kanallar.** results/benzer kaydındaki `dersler` (yt, tt, ig ayrı) yalnız ipucudur: başlık ve kanca seçerken bak, kendi kanalının derslerinin önüne geçirme. Oradaki kanalların başlığı, hikâyesi, karakteri ya da sahnesi kopyalanmaz, adları videoda ve metinde geçmez.

## Hazır parçalar
- **Mekân** `m_ad(c,t,v)`: m_oda 0-3, m_sokak 0-2, m_stadyum 0-1, m_sinif 0-1, m_uzay 0-1, m_park 0-2, m_mutfak 0-1, m_sahne 0-2, m_col 0-2, m_kale 0-1, m_deniz 0-1, m_isin 0-5. Topkafa ayağı y 1600-1700.
- **Eşya** `e_...`: masa, bilgisayar, telefon, top, kaktus, kapi, dugme, kutu, saat, para, kupa, robot, araba, gecit, balon (konuşma balonu), `yaz` (küçük yazı).
- **Etki** `f_...`: konfeti, patlama, duman, isilti, ates, hiz, flas.
- **Hareket** `h_...`: bekle, konus, yuru, kos, zipla, sasir, korku, dans, goster, dusun, salla, uzgun, yorul. İki hareket arası `h_gec(a,b,k)`. Düşme ve dönme `topkafa_don`. Kamera `kam_ac` ... `kam_kapat`, geçiş `gecis`.
- **Ses** (`ses.py` içindeki OLAY satırı): dusme vurus hizli hizli_uzun tak metal cam buyu kotu iyi bulus parilti tik para hata zipla kazandi guc dolum dolum_uzun bip patlama sonme isinlan zap ruzgar yagmur esinti; Topkafa mırıltıları s_hmm s_aa s_oo s_vay s_eyvah s_hihi s_ay s_tamam s_nerede s_uf. MUZIK: neseli, gizemli, gergin, epik, sakin, yok.

## Arka plan resimleri (klasik videolar)
Kullanıcının kararı (23 Aralık 2026): Leonardo'nun resmi de videosu da YALNIZ hikâye modunda kullanılır (`hikaye/HIKAYE.md`). Klasik videoda Leonardo'ya hiçbir iş gönderilmez, hak harcanmaz.
1. **Hazır resimler:** `depo/arka/LISTE.md` (al: `cd depo && git sparse-checkout add /arka/LISTE.md`). Daha önce çizilmiş, uyan resim varsa kullan (`git sparse-checkout add /arka/<ad>.jpg`, sonra `is/arka/` içine kopyala, `bash resim.sh <ad>`). Son üç videoda kullanılmış mekânı tekrar kullanma. Uyan yoksa mekânı setten kur ya da kendin çiz.
2. **Canlandır:** resim tek başına donuk durur. Her resimli sahnede en az üçü olsun: yavaş kamera (`kam_ac`, yakınlık en az 1.03), resimdeki ışıkların üstüne `f_titrek`, havada `f_ucusan` (ateş böceği, toz, kar, yağmur, köz, yaprak), sahnede hareket eden bizim eşyalarımız ya da kişilerimiz, `f_ortam` (karakterlerden sonra). Topkafa'nın altına `shadow` koy, ayakları resimdeki zemine bassın.

## Animasyon kütüphanesi (iş fikri ve klasik videolar)
Kullanıcının seçtiği yalnız altı mod vardır: `para` (para yığını), `telefon` (bildirimler), `dunya` (küre ve yaylar), `parca` (parçalarına ayırma), `harita` (rota), `hologram` (ışıklı plan). Başka stil kullanılmaz; görev metninde daha büyük bir sayı yazıyorsa eskidir.
- **Meslek videoları (kartta `arastirma` varsa):** 4-8 klip, hangi anda hangisi `MESLEK.md` içinde yazar.
- **İş fikri videoları (kartta `isFikri` varsa):** kullanıcı bu modları özellikle bunlarda istiyor. 4-8 sahnede kullan, kalanı setteki mekânlarda geçsin.
- **Öteki klasik videolar:** yalnız sahneyi daha anlaşılır yapıyorsa, en çok 3 klip. Gerekmiyorsa hiç indirme.
- Kullanacaksan `cd depo && git sparse-checkout add '/animasyon/' && cd ..`, sonra `depo/animasyon/KULLANIM.md` belgesini baştan sona oku ve `LISTE.jpg` resmine bak. Yalnız oradaki `kur.sh` çalıştırılır.
- **Topkafa'nın görünümü değişmez (kullanıcı kuralı, 24 Aralık 2026):** her videoda yalnız `topkafa.h` içindeki 2 boyutlu çizimdir. 3 boyutlu, bloklu ya da başka stilde Topkafa YAPILMAZ.
- **Beğeni kapısı:** önce kareye bak; saçma, boş ya da zayıf duran klibi kullanma.
- Hikâye modunda kullanılmaz.

## Videolar birbirine benzemesin
- Hazır parçalar başlangıçtır. Her videoda hikâyeye özel en az iki yeni şey çiz (o konunun eşyası, kılığı, yaratığı, tabelası). Topkafa'ya konuya uygun bir ayrıntı ekle (şapka, pelerin, forma rengi gibi, kafasının ya da gövdesinin üstüne çizerek).
- Kullanılan mekânlar video kartlarının `mekan` alanında yazar. Son üç videodaki mekân ve `v` ikilisini tekrar kullanma. Bitirirken kendi kartına `mekan` alanını yaz (örnek: "oda 2, uzay 1").
- 10 saniyede en az üç farklı görüntü (mekân, yakınlık ya da olay) olsun. `iskelet.c` içindeki kutu hikâyesi yalnız örnektir, kullanma.
- Mekân setinde yoksa (denizaltı, hastane, savaş alanı gibi) kendin çiz; `mekan.h` içindeki `dol`, `ciz_`, `poly`, `bulut`, `parke`, `pencere`, `agac`, `yildizlar`, `toz` yardımcıları işini kolaylaştırır.

## Değişmez kurallar
- Her yazı, başlık ve ses metni Türkçe. Görüntüde İngilizce tek kelime olmaz. ı, ş, ğ, ü, ö, ç karelerde doğru çıkmalı.
- Blender yok, Nim yok. Çizim C + cairo (gerekince animasyon kütüphanesinden klip), video FFmpeg. 1080x1920, 30 kare, H.264, yuv420p. Süre kartın `seconds` alanı kadar. Yeni klasik video en az 60 saniyedir. Kartın fikri kısaysa süre bekleyen sahneyle, yavaşlatmayla ya da tekrarla doldurulmaz: olay hemen başlar, sorun büyür, en az iki kez yön değiştirir, zor karar anı gelir, sürprizle döner ve soruyla biter. 23 Aralık 2026'dan önce eklenen kartlar kendi süresinde kalır.
- Referansın kopyası olmaz: yalnız izleten mantığı alınır. `topics` ve bitmiş videolarda olan fikir tekrar edilmez.
- Gerçek kişi yüzü, marka ya da tanınan başka çizgi karakter çizilmez. Uydurma rakam ya da bilgi yazılmaz.

## Topkafa
Yuvarlak beyaz kafa, lacivert ceket, beyaz gömlek, iki sarı düğme, koyu gri pantolon, pembe yanak. Karakteri yeniden çizme. Alanlar: `agiz` 0 gülümseme, 1 "O", 2 düz, 3 açık gülme, 4 üzgün; `saskin` 0..1; `bakx`, `baky` -1..1; `lx ly rx ry` el yerleri; `zipla`, `egil`, `basik`, `gozluk`. Ölçek 1.5-2.2 arası iyi durur. Hiç donuk durmaz. Eller kafanın arkasında kalmasın.

## Kurgu
- 0-1 sn: ilk karede merak var, olay başlamış olmalı. İlk altyazı en çok 5 kelimedir, ayrıca başlık yazısı konmaz.
- 1.5-2.5 saniyede bir yeni bir şey olur. Her tekrar öncekinden büyük ya da daha garip.
- Zirve sona yakın. Son sahne beklenmedik, komik ve sessiz izleyen birinin de anlayacağı kadar açık olmalı. Mümkünse son kare ilk kareye bağlanır.
- Altyazı ve duygu: aşağıdaki "Altyazı ve duygu biçimi" bölümü ZORUNLUDUR. Üstte 200, altta 350, sağda 140 pikselde önemli şey durmaz (uygulama düğmeleri kaplar).
- Ses olayla aynı karede başlar.

## Altyazı ve duygu biçimi (her YENİ videoda zorunlu, kullanıcı seçti)
Kullanıcı bu biçimi 23 Aralık 2026'da kalıcı kural yaptı. Çizen parça `altyazi.h` (iskelette hazır bağlı); `baslik` videoda kullanılmaz. Başkasının karakteri, sahnesi ya da cümlesi alınmaz, yalnız anlatım biçimi uygulanır.
**Yazı**
- `altyazi(c, metin, bas, son, t)`: kalın tırnaklı harf, siyah kenar, göğüs hizası (y 1400), 1-3 satır, düz durur. Zıplayan, eğik, kelime kelime gelen yazı yok. Karakterin yüzünü kapatıyorsa karakteri ya da kamerayı kaydır, yazıyı taşıma.
- **Sarı yazı:** söylenen kelime sesle yanar (`SEN.md`). Aşağıdaki kilit söz biçimi yalnız döküm alınamayınca, yedek yolda kullanılır. Her altyazıda cümlenin duygusunu taşıyan 1-3 kelime `*` içine alınır ve sarı olur: `Kimse *inanmadı.*` Gerisi beyaz kalır. Hep son kelime olmasın, en önemli olan olsun. Lafı gediğine koyan kısa bir karakter sözü bütünüyle sarı olabilir, videoda en çok 2 kez. Merak cümlesinin ilk parçası vurgusuz kalır. `bolum.senaryo` içinde `vurgu` varsa sarı olacak parça odur.
- Anlatıcı "sen" diyerek konuşur (`SEN.md`). Karakterin ağzından çıkan söz “ ” içinde yazılır; videoda 2-6 karakter sözü olsun.
- Kısa ve tam cümle, sonunda nokta ya da işaret: 2-5 kelime, en çok 7. Ekranda 1.3-3 saniye. Her cümlede sahnede yeni bir şey olur.
- Merak cümlesi bölünür: önce virgülle biten kısa parça ("Ama arkasında,"), ardından asıl olay. En çok 2 kez, biri sona yakın.
- Dizi videosunda üstte `rozet(c,"2. BÖLÜM")` durur.
**Duygu** (yazı süslenmez, sahne anlatır; en az 3 farklı duygu, art arda aynısı yok)
- Şok, korku: `kam_ac` ile yüze hızlı yakınlaşma (z 1.8-2.3, sars 10-16), `saskin` 1, `d_sok`.
- Kahkaha, alay: `d_zemin(c,0,t)` sarı zemin, çarparak gelen `d_damga(...,"HAHAHA",...)`.
- Öfke, patlama: `d_zemin(c,1,t)` kırmızı ışınlı zemin, yakın plan, açık ağız.
- Sevgi, özlem: sıcak mekân, `d_kalp`. Kurnazlık, zafer: yan bakış, `d_pirilti`.
- Tehdit, sır, dönüm: `d_karar` (kam_kapat'tan sonra), yalnız o kişi aydınlık. Gece, sonuç: `d_zemin(c,2,t)`.
- Anlatılan şey gösterilir: karakter bir şey söylerken ya da düşünürken `d_balon` içinde resmi çizilir. Hüküm `d_damga` ile basılır (tip 1 "HÂLÂ YOK", tip 2 "AFERİN", tip 3 sarı lakap etiketi). Sesin geldiği yer `d_ses`.
- Renkli zemin 1-2 saniyelik tepki sahnesidir; olayın kendisi mekânda geçer.
**Akış** (30 saniyeden uzun videoda): 0-4 sn hikâyenin en ilginç özeti iki cümleyle; dizi ise ardından 2.5 sn `d_jenerik`; sonra olay sırayla; sona yakın `d_soru` kartı (seyirciye tek soru, YORUMA YAZ); sorudan SONRA 4-6 saniyelik son şaşırtma. 30 saniyeden kısa videoda jenerik yoktur, soru kartı en çok 3 sn sürer.
**Ses tonu** (`konusma` içindeki `isaret` ve `duygu`)
- Anlatıcı sakin, alçak ve düz konuşur, cümle sonunda sesi düşer: calm storyteller, matter-of-fact.
- Karakter sözü anlatıcıdan belirgin canlı ve tizdir; her karakterin tonu ayrı olur: bright and eager, childlike excitement, tired and disappointed.
- Şaka ve dönüm cümlesi bağırılmaz, daha kısık ve yavaş söylenir: deadpan, quiet and slow. Bağırma yalnız öfke patlamasındadır.
- Altyazılar arasında 0.3-0.6 saniye boşluk, dönümden önce 0.8-1 saniye sessizlik bırak.
- `yazi` ve `soz` alanlarına `*` yazılmaz; tırnaklar kalır. Ton, sahnede gösterilen duyguyla aynıdır.
**Denetim (3. aşama)**: yazı yüzü kapatıyor mu, her cümlede doğru söz mü sarı, ı ş ğ ü ö ç doğru mu, ekranda `*` kalmış mı, duygu sessiz izlerken de anlaşılıyor mu?
Dizinin eski bölümünden kopyalanan `film.c` içindeki eski `yazi` ve `baslik` bunlarla değiştirilir; karakter ve mekân aynı kalır, eski bölümün videosu değişmez. Düzeltme isteğinde (`duzeltme`) istenmedikçe eski videonun yazı biçimini değiştirme.

## Düzeltme isteği (kartta `duzeltme` alanı dolu)
Kullanıcı bitmiş bir videonun değişmesini istedi. `duzeltme` alanı onun bu video için yazdığı istektir; yalnız bu videonun içeriği için uygula.
- **Önce karar ver: aynı videonun düzeltilmesi mi, yeni bir video mu?** İstek yeni bölüm, devam, başka konu ya da bambaşka bir hikâyeyse bu YENİ videodur ve eski kartın üstüne YAZILMAZ. O zaman:
  1. Eski kartı hemen eski haline getir: stage 8, queued false, stopped false, `duzeltme` "", log "Yeni bölümü ayrı kartta hazırlanıyor.". Eski videosuna, kapaklarına, metinlerine, altyazılarına, paylaşım ve yıldız kayıtlarına dokunma.
  2. `videos/<yeni kimlik>` (uuidgen) adlı yeni kart aç: title, idea (isteğin kendisi), kind, seconds, at (şimdi), queued false, stage 1, runAt, steps {"1": ...}, `onceki`: eski kartın kimliği. Varsa eski kartın `ref` alanını taşıma.
  3. Bütün aşamaları yeni kartta sürdür. Bundan sonra "kart" yeni karttır.
- Aynı videoyu düzeltiyorsan eski kartta kal ve aşağıdakileri uygula.
- Kartta `kaynak` alanı varsa (örnek "kaynak/sakin-acma") o klasörü depodan al ve yalnız istenen yerleri değiştir. Eski kartlarda bunun yerine `kaynakIds` olabilir, o dosyalar `read_asset` ile inir. İkisi de yoksa eski videoyu (`assetId`) indirip karelerine bak, aynı fikir ve aynı görünümle yeniden yap, istenen değişikliği uygula.
- Kartta `duzeltmeler` varsa kullanıcının önceki istekleridir: yeni istek açıkça değiştirmedikçe onlar da geçerli kalır, geri alınmaz. Bu alanı silme, değiştirme.
- İstek süreyi ya da sonu değiştiriyorsa `seconds` ve `idea` buna göre değişebilir. İstenmeyen şeyi değiştirme.
- `log` alanı "Senin yüklediğin video" ile başlıyorsa video kullanıcının kendi dosyasıdır: görüntüsünü yeniden çizme. Yalnız kapak, başlık, açıklama ve etiketleri düzelt; istek bundan fazlasıysa stage 8 yap ve log alanına neden yapılamadığını yaz.
- Bitince yeni `assetId`, kapaklar ve yeni adlı bir dosyayla `mediaUrl` yaz; `duzeltme`, `review`, `reviewNote` alanlarını boşalt (""), `sessizId` ve `ses` alanlarını "Otomatik seslendirme" bölümüne göre YENİDEN yaz (eskisi kalmasın), log alanına neyi değiştirdiğini tek cümleyle yaz. Eski dosyaları silme. Yapılamazsa stage 8 ve queued false yap, eski video kalsın.

## Dizi bölümü (kartta `bolum` alanı dolu)
Bu kart bir dizinin YENİ bölümüdür. Fikir ve senaryo panelde yazıldı, kullanıcı gördü ve gönderdi. Yeniden fikir arama, senaryo yazma. `tur` "hikayeModu" ise çizim `hikaye/HIKAYE.md` ile yapılır ("Dizide süreklilik" bölümü dahil); aşağıdaki `film.c` kopyalama yalnız klasik bölüm içindir.
- **Eski bölüme ASLA yazma.** Bütün yazmalar yalnız bu kartın kimliğine yapılır. `onceki` kartı ve dizinin öteki kartları yalnız okunur. Yeni bölümün mp4 dosyası, `kaynak/` klasörü ve kapakları yeni adla kaydedilir (örnek: topkafa-dort-anahtar-2-bolum.mp4, kaynak/dort-anahtar-2). Aynı adda dosya ya da klasör varsa üstüne yazma, başka ad seç.
- 0. bölümdeki analiz kapısı geçerlidir. Hafıza, strateji kılavuzu taraması ve yeni fikir arama ATLANIR.
- **1. aşama kısa:** `onceki` kartın `konusma`, `mekan` ve `kaynak` alanlarını oku, o `kaynak` klasöründeki `film.c` ve `ses.py` dosyalarını al. Karakterlerin çizimi, renkleri, sesleri ve mekân resimleri oradan aynen kopyalanır; yalnız sahneler yenidir. steps.1 notuna `bolum.kaldigi` alanını tek kısa cümleyle yaz ("Kaldığımız yer: ..."). Hemen 2. aşamaya geç.
- **Senaryo:** `bolum.senaryo` sırayla kullanılır. `yazi` altyazıdır, aynen yazılır; yalnız yazım yanlışı düzeltilir. `sahne` ekranda ne olacağını, `duygu` ve `isaret` ses tonunu söyler. Süreyi `seconds` alanına göre altyazılara dağıt. `konusma` alanı bu listeden yazılır.
- `bolum.senaryo` boşsa altyazıları `bolum.konu` ve önceki bölümün `konusma` alanından sen yaz.
- `bolum.not` kullanıcının kendi isteğidir, senaryodan önce gelir; gereken yeri değiştir.
- `bolum.ders` önceki bölümün analizidir, 3. aşamada karelere bakarken uygulandığını denetle.
- Gerçek tarih anlatan dizide her bilgiyi en az iki güvenilir kaynaktan doğrula; doğrulanamayan altyazıyı doğrusuyla değiştir ve notta söyle.
- Açılış karesi önceki bölümden farklı olsun. Videoda ve kapakta bölüm numarası görünsün ("Kapak düzeni" bölümü, `"tur":"dizi"`). `dizi`, `bolum` ve `onceki` alanlarını silme, değiştirme. `settings/diziler` belgesine dokunma; panel bölümü diziye kendisi ekledi.

## Yeniden tasarım (kartta `yeniden` alanı dolu)
Kullanıcı, analiz edilmiş kendi videosunun hataları düzeltilmiş YENİ bir sürümünü istedi. Bu yeni bir videodur: eski karta (`onceki`), eski videoya ve paylaşım kayıtlarına dokunma.
- `yeniden.duzelt` listesindeki her madde yapılır, `yeniden.ders` ana kuraldır, `yeniden.koru` aynı kalır, `yeniden.not` kullanıcının kendi sözüdür ve hepsinden önce gelir. `yeniden.neden` yalnız bilgi içindir.
- Eski videoyu tanı: `onceki` varsa o kartın `idea`, `konusma`, `mekan`, `kaynak` alanlarını oku; `kaynak` klasörü varsa depodan al ve oradan başla, yoksa eski kartın `assetId` dosyasını `read_asset` ile indirip en az 16 karesine bak. `onceki` yok ama `yeniden.eskiVideo` varsa o dosyaya bak. İkisi de yoksa hikâyeyi `idea` ve `yeniden.not` alanlarından kur. `yeniden.url` linkini açma.
- Aynı hikâye ve aynı ana fikir kalır, ama video gözle görülür biçimde farklı olsun: açılış karesi, sahne sırası ve temposu yeniden kurulur. Eskisinin bir iki yeri değişmiş kopyası olmaz. Süre `seconds` alanıdır. Gerçek olaylarda bilgi değiştirme.
- Düzeltme yayın saatiyle ilgiliyse videoda uygulanmaz, atla.
- 4. aşamada her `duzelt` maddesini karelerde tek tek denetle. Uygulanmayan varsa düzelt.
- Başlık ve kapaklar eskisinden farklı olsun, başlıkta "yeni sürüm" yazmasın. `difference` alanına eski sürümden farkını, `log` alanına hangi düzeltmelerin yapıldığını tek cümleyle yaz.

## Kapak düzeni (bütün yeni videolar, zorunlu)
Kullanıcı kuralı, 24 Aralık 2026 ("uygula"): izleyici profilde hangi diziyi, kaçıncı bölümden izleyeceğini kapaktan anlar. İki kapak da `kapak.py` ile çizilir; `KAP` ya da `plan.json` içindeki eski kapaklar kullanılmaz (onlar yalnız betik çalışsın diye durur). `kapak.json` dosyasını 6. aşamadan ÖNCE yaz; `bitir.sh`, `bitir-sen.sh` ve `kur.py` kapakları kendisi çizer. Biçimi `kapak.py` başında. Sonradan düzeltmek için yalnız `python3 kapak.py` yeter.
- **Türü seç:**
  - Kartta `arastirma` varsa, ya da `isFikri` kartı bir mesleği anlatıyorsa: `"tur":"meslek"`, `"meslek":"LİMAN KILAVUZ KAPTANI"`. Alttaki "NE KADAR KAZANIYOR?" ve "? KAZANÇ" rozeti kendiliğinden gelir. Kazanç rakamı kapağa YAZILMAZ.
  - Kart bir dizinin bölümüyse (`dizi` ya da `bolum` dolu, ya da kimliği veya `onceki` kimliği `settings/diziler` içinde): `"tur":"dizi"`, `ad` ve `bolum`. Ad için önce `settings/diziler` içindeki `ad`, orada yoksa `dizi.ad`. Son bölümde `"final":true`.
  - Öteki her video: `"tur":"tek"`.
- **Renk diziye aittir:** önceki bölümün `kaynak` klasöründe `kapak.json` varsa `ad`, `renk` ve `koyu` oradan AYNEN alınır. Yeni dizide `renk` boş kalabilir, betik adına göre seçer; panelde duran başka bir diziyle aynı renk çıkarsa paletten başkasını `renk` alanına yaz. Yeşil yalnız meslek, sarı yalnız tek bölümlük içindir.
- **Merak cümlesi:** `s1` ve `s2`, her biri 2-3 kısa kelime, en çok 18 harf, büyük harf. Yarım kalmış bir olay söyler, sonucu söylemez, videoda olmayanı vaat etmez. "Sen" dili uygunsa kullanılır. Örnek: "DÖRT KİŞİDEN / BİRİ YALANCI", "TELEFON ÇALIYOR / ARAYAN SENSİN".
- **Resim:** klasikte `an` (altyazısız temiz çizilir), hikâye modunda `resim` (`re/N.jpg`). Yüzü büyük, arkası sade, içinde yazı ya da rakam olmayan sahne seç. Aynı dizinin bölümlerinde farklı sahne kullan. İki kapakta sahne ve cümle farklı olsun; ilki asıl kapaktır, panelden inen odur.
- **Denetim:** `kapaklar.jpg` profildeki kırpılmış halidir, mutlaka bak: yazı yüzü kapatıyor mu, rozet bir yüzün üstüne geliyor mu, küçükken okunuyor mu? `y` ile kaydırıp düzelt.
- `kapak.json` ile birlikte asıl kapağı da (`kapak1.jpg`) `kaynak/<video adı>/` klasörüne koy, mp4 ile aynı gönderimde yolla.
- **Paylaşımda kapak (zorunlu):** kullanıcı videoyu panelden paylaşınca kapak da kendiliğinden gitsin diye karta iki alan yaz: `kapakUrl` = `https://raw.githubusercontent.com/akgulhakkix61-oss/topkafa-videolar/main/kaynak/<video adı>/kapak1.jpg` ve `kapakId` = `coverIds` içindeki İLK kimlik. Dosya depoya gerçekten gittikten sonra yaz. İkisi eşleşmezse panel kapağı göndermez.
- **Kapak videonun içinde (zorunlu, kullanıcı kuralı, 24 Aralık 2026):** kullanıcı kapağı ayrıca indirmek istemiyor. Klasik, hikâye, meslek, iş fikri, hızlı merak ve dizi bölümü fark etmez: `kapaklar.jpg` denetlenip kapak kesinleşince, dosyaları panele ve depoya yüklemeden HEMEN ÖNCE iki dosyaya da kapağı koy: `bash kapak-koy.sh cikti-sesli.mp4 kapak1.jpg cikti-sesli.mp4`, sonra sessiz dosya için aynısı (ikisi aynı anda çalışabilir, 80 saniyelik video 1-2 dakika). İlk 3 karenin yerine kapak gelir; süre, ses ve altyazı zamanı değişmez. Çıkan dosyanın ilk karesine bak (`ffmpeg -v error -y -i cikti-sesli.mp4 -frames:v 1 ilk.jpg`): kapak görünmüyorsa kartı bitirme. Önizleme karelerini ve açılış sahnesini bu kareye göre değerlendirme.
- Kapak sonradan değişirse dosyayı YENİ adla koy (`kapak1-b.jpg` gibi, eski adres bir süre eski resmi verir), `kapakUrl` ve `kapakId` alanlarını yeniden yaz, `kapak-koy.sh` komutunu yeni kapakla yeniden çalıştırıp videoyu da yenile. Bu, düzeltme kartlarında ve kullanıcının kendi yüklediği videolarda da geçerlidir.
- Eski videoların kapaklarına kullanıcı istemeden dokunma.

## Kaynağı sakla
Her video bitince `film.c` ve `ses.py` dosyalarını depoda `kaynak/<video adı>/` klasörüne koy, mp4 ile aynı gönderimde yolla ve klasör yolunu kartın `kaynak` alanına yaz. Panele kaynak dosyası yükleme. Depo herkese açıktır: panel verisi, analiz, kişisel bilgi ya da şifre koyma.

## Linkten gerçek hikâye (kartta `tur`: "hikaye")
Kullanıcı gerçek bir hikâye anlatan videonun linkini verdi (`kaynakLink`). Video baştan sona incelenir, anlattığı olay Topkafa ile YENİDEN anlatılır. Buradaki `kaynakLink` referans (`ref`) değildir; bu linki açmak işin kendisidir. 1. aşamanın süresi bu kartlarda 5 dakikadır.
1. **İzle.** Linki tarayıcıda aç. Varsa sayfanın kendi altyazısını ya da dökümünü baştan sona oku. Yoksa videoyu baştan sona dolaş: 20-30 anda durdur, görüntüye ve ekrandaki yazılara bak; açıklamayı da oku. Olayları sırayla yaz: kim, nerede, ne zaman, ne oldu, sonunda ne oldu. Sayfa giriş ya da CAPTCHA isterse aşmaya çalışma. Anlatım yalnız sesteyse ve yazılı hiçbir karşılığı yoksa sesi duymuş gibi yapma; görüntü, başlık ve açıklamadan hangi olay olduğunu bul, 2. adımda kaynaklardan tamamla. Olay anlaşılamıyorsa stopped true yap ve log alanına "Videodaki hikâye okunamadı, yazılı altyazısı olan bir link dene." yaz.
   **Süre:** kartta `sureAyni` true ise linkteki videonun süresini sayfadaki oynatıcıdan oku ve kartın `seconds` alanına yaz (tam saniye, en az 60, en çok 90; daha kısa video hikâyenin eksik kalan yanlarıyla 60 saniyeye tamamlanır, daha uzunu 90 saniyeye özetlenir). Süre okunamazsa 60 kullan ve notta söyle. Yalnız bu kartlarda `seconds` değiştirilir; `sureAyni` false ise seçilen süreye uyulur.
2. **Doğrula.** Olayı web aramasıyla en az iki bağımsız, güvenilir kaynaktan kontrol et (müze, üniversite, resmî kurum, ansiklopedi, büyük haber kuruluşu). İsim, tarih ve sayılar kaynağa göre yazılır. Videodaki yanlış bilgi düzeltilir, doğrulanamayan ayrıntı kullanılmaz. Olay uydurma çıkarsa gerçekmiş gibi anlatma: stopped true yap, nedenini log alanına yaz.
3. **Baştan anlat.** Olaylar ortaktır, anlatım senindir. Kaynak videonun cümleleri, sahne düzeni, kurgusu, esprileri, karakterleri, görüntüsü, müziği ve sesi KULLANILMAZ. Başlangıcı en çarpıcı andan kur, sonra sırayla ve herkesin anlayacağı sadelikte anlat: her sahnede tek bilgi, neden-sonuç açık olsun. Topkafa olayın içinde bir tanık ya da kahramandır. Altyazılar anlatımı tek başına taşımalı, çünkü sonra aynen seslendirilecek.
4. **Sınırlar.** Gerçek kişilerin yüzü çizilmez, sade çizgi karakter kullanılır ve kimseye uydurma söz söyletilmez. Yaşayan özel kişilerin adı ve bilgisi yazılmaz. Ölüm, savaş gibi acı olaylarda kan ve şiddet gösterilmez, kurbanla alay edilmez; mizah Topkafa'nın şaşkınlığından gelir. Tartışmalı siyasi konuda taraf tutulmaz.
5. **Karta yaz:** `title` (hikâyenin kısa adı), `kind` "Gerçek hikâye", `kaynaklar` [{ad, url}] (doğruladığın sayfalar, 2-4 tane), `difference` (kaynak videodan farkı). YouTube açıklamasının sonuna "Kaynak: ..." ekle. 1. aşama notunda hangi olay olduğunu ve kaç kaynaktan doğrulandığını söyle.

## Konuşma metni: altyazının aynısı + ses tonu (her videoda)
Video ElevenLabs ile seslendirilir (sonraki bölüm). Konuşma, ekrandaki altyazının AYNISIDIR. Yeni söz, tepki, yorum ya da ek kelime ASLA yazılmaz; altyazı kısaltılmaz, değiştirilmez. Senin eklediğin tek şey, sahnedeki duyguya uyan ses tonudur. 7. aşamada paylaşım metinleriyle birlikte hazırla ve bitirirken kartın `konusma` alanına koy:

    konusma: [{"bas": 11.5, "son": 13.2, "yazi": "Domuz öldü", "duygu": "üzgün", "isaret": "sighs sadly", "soz": "Domuz öldü"}, ...]

- Her altyazı (`YAZ` satırı) bir kayıttır, sıra ve saniyeler filmdekinin aynısıdır. İki satırlı altyazı tek kayıtta boşlukla birleşir. `soz`, `yazi` ile birebir aynıdır. Konuşma balonu ve tabela yazıları girmez.
- `isaret` ElevenLabs v4 için İngilizce ses tonu, 1-4 kelime (gasps in shock, whispers nervously, laughs with relief gibi). Sahnedeki olaya ve yüz ifadesine göre seçilir, art arda aynısı kullanılmaz. `duygu` Türkçe tek kelimedir.
- Altyazılar sesli okunacağı için filmi yaparken doğal ve konuşulur yaz, süresine sığdır (saniyede en çok 10 karakter, sayılar okunuşuyla sayılır).
- Aynı anda `konusmaId` alanına bu videonun SESSİZ dosyasının kimliğini yaz (sesli videoda `sessizId`, seslendirme olmadıysa `assetId`). Panel altyazıların bu videoya ait olduğunu buradan anlar; yazılmazsa altyazılar gösterilmez.
- Düzeltmede ya da aynı kartta yeni bölüm yapıldığında kartta ESKİ videonun `konusma` kaydı durur. Onu asla bırakma: `konusma` ve `konusmaId` her yeni videoda baştan yazılır.

## Otomatik seslendirme (her YENİ videoda zorunlu, kullanıcı 23 Aralık 2026'da istedi)
Her yeni videoyu, yeni bölümü ve düzeltmeyi sen seslendirirsin. Kullanıcının kendi yüklediği videolar (`own`) ve eski hazır videolar seslendirilmez. 6. aşamada `bitir.sh` sessiz videoyu çıkardıktan, `son.jpg` denetlendikten SONRA yapılır; böylece bozuk video için hak gitmez.
1. **Metin.** `konusma` listesini yaz. `yazi.json`: `[[bas, son, "altyazı"], ...]`, `YAZ` satırlarının aynısı, `*` işaretsiz. Ses metni: her altyazı ayrı satırda, başında köşeli ayraçta `isaret`: `[calm storyteller, low voice] Gece üçte telefon çaldı.` Altyazının tek harfi değişmez, kelime eklenmez.
2. **Hak.** ElevenLabs bağlantısındaki `account_get_usage` ile kalan hakka bak (character_limit - character_count). Metnin toplam harf sayısından (ayraçlar dahil) azsa seslendirme yapma, "Olmazsa" maddesine geç. Hak ya da plan satın alma, bağlantı ayarı değiştirme.
3. **Bir kez üret.** `creative_generate_speech`: model_id `eleven_v4`, voice_id `DpEiQMnL9WxMsymCsjPY` (Emrullah, kullanıcının seçtiği anlatıcı), generations_count 1. Video başına YALNIZ BİR üretim; beğenmedim diye ya da hata aldım diye tekrarlama, her çağrı hak harcar. 15 saniye bekle, `creative_get_flow_run_status` ile bitmesini gör, `creative_get_generations` ile `preview_url` al, `curl -sS -o ses.mp3 "<adres>"` ile indir. Adresi ve hesap bilgisini hiçbir yere yazma. Bağlantıdaki başka araçları (görsel, video, müzik, agent, çalışma alanı) kullanma; tek istisna sen tarzında bir kezlik `creative_transcribe_audio`.
4. **Birleştir.** `bash sesli.sh <saniye> cikti.mp4 ses.mp3 yazi.json cikti-sesli.mp4`. Konuşmayı böler, altyazıların saniyesine koyar, müziği ve karakter seslerini çıkarır, efektleri çok kısar. Bu kısık ayar kullanıcının kuralıdır, yükseltme. Çıktıda "GEÇ KALDI" varsa o altyazının süresini `film.c` ve `yazi.json` içinde uzatıp videoyu yeniden çıkar, AYNI ses.mp3 ile yeniden birleştir.
5. **Yaz.** İki dosyayı da panele yükle. `assetId` sesli video, `sessizId` sessiz video, `konusmaId` = `sessizId`, `ses` = {metin: ses metni, at: <ms>}. Deponun köküne ve `mediaUrl` alanına SESLİ video gider. `ses.mp3` ve `yazi.json` `kaynak/<ad>/` içine konur. log alanına "Emrullah seslendirdi." ekle.
**Düzeltmede:** altyazılar değişmediyse `kaynak/<ad>/ses.mp3` yeniden kullanılır, yeni ses üretilmez.
**Olmazsa** (hak yetmedi, bağlantı yok, indirme olmadı): video durdurulmaz. Sessiz videoyu `assetId` yap, `sessizId` ve `ses` boş kalsın, `konusmaId` = `assetId`. log alanına ve activity'ye sebebi tek sade cümleyle yaz (örnek: "Ses hakkın yetmedi, video sessiz hazırlandı.").

## Yeni parçaları sakla
Set zamanla büyür. Bu videoda çizdiğin ve başka videolarda da işe yarayacak eşya, kılık ya da mekânı (en çok 3 tane) `depo/set/ekler.h` dosyasının SONUNA ekle: ad `e_`, `f_` ya da `m_` ile başlasın, konum ve ölçek alsın, üstünde tek satır Türkçe açıklama olsun. Yalnız bu hikâyeye özel şeyi ekleme. Eklemeden sonra `iskelet.c` bu dosyayla derlenmeli (`gcc -fsyntax-only -Idepo/set depo/set/iskelet.c $(pkg-config --cflags cairo)`); derlenmezse eklemeyi geri al. Setin öteki dosyalarını değiştirme. Yeni üretilen ses de `set/banka/` içine mp3 olarak eklenebilir. Hepsi videonun gönderimiyle birlikte gider. Gönderim reddedilirse `git pull --rebase` yapıp bir kez daha dene.

## Hazır kurgu (kartta `arastirma` ya da `isFikri` varsa)
Kullanıcı kuralı, 24 Aralık 2026: meslek ve iş fikri videolarında fikir ve kurgu adımı yoktur, doğrudan sahnelere geçilir. Kurgu `idea` alanında hazırdır.
- Klasikte 1. aşama YOKTUR. Kart `stage: 2` ve yalnız `steps.2` ile sahiplenilir. Yeni fikir arama, kurguyu yeniden yazma, kanal analizi bekleme, strateji ve geçmiş video taraması yapma.
- `idea` cümlelerini sırasıyla sahnelere böl, kara listeye bak, hemen `film.c` yaz; bu bölme 2. aşamanın içindedir. Olaylar ve sıraları değişmez, uzun cümle anlamı aynı kalarak kısa altyazılara bölünür.
- Hikâye modunda senaryo aşaması yalnız hazır kurguyu sahnelere bölmektir.
- Kartta `duzeltme` varsa istenen düzeltme yapılır, gerisi aynı kalır.
- `isFikri` videosunda ayrıca meslek kuralları KULLANILMAZ; kanca ve bitiş `idea` metnindeki gibidir.

## Meslek videosu (kartta `arastirma` varsa)
Ayrı bir türdür. Bu belgeyle birlikte `MESLEK.md` belgesini de baştan sona oku; kanca, akış, bitiş, dersler ve kıyas orada yazar ve çelişkide o kazanır. Kartta `arastirma` yoksa `MESLEK.md` okunmaz, meslek kancası ("ne kadar kazanıyor?") ve meslek bitişleri kullanılmaz, paneldeki `meslek` koleksiyonuna bakılmaz.
Strateji kılavuzunda bir ders çıkarırken videonun türüne bak: `arastirma` olan videonun dersi `kutuphane` içine yazılmaz, ortalamalara katılmaz.

## Üretim sırası
Paneldeki geri sayım aşama saatlerinden hesaplanır. Her aşamaya geçerken `date +%s000` komutunu o anda yeniden çalıştır ve `at` ile `runAt` alanlarına tam o sayıyı yaz. Saati yuvarlama, tahmin etme, eskisini kullanma.
1. Önce "Strateji kılavuzu" bölümünü uygula, `kilavuz` alanını yaz. Fikri saniye saniye yaz, hangi hazır parçaların kullanılacağını seç. Kartın `idea` alanını değiştirme, yalnız geliştir.
2. `film.c`: sahneler (`KUR`), yazılar (`YAZ`), eski kapak satırı (`KAP`, yer tutar). Asıl kapaklar `kapak.json` ile, "Kapak düzeni" bölümüne göre.
3. `bash kare.sh 0.2 1.5 3 ...` (8-12 an; ilk dördü panel önizlemesi olur). `kareler.jpg` resmine bak. `on1.jpg`..`on4.jpg` dosyalarını panele yükle (`frameIds`).
4. Yalnız `ref` varsa: hazır analizdeki merak anlarıyla kıyasla. `ref` olsun olmasın karelerde şunları denetle: ilk kare merak uyandırıyor mu, taşan ya da kesilen yazı var mı, el ve kol doğru mu, son sahne anlaşılıyor mu, stil kareleriyle aynı dünyadan mı? Kuşkulu kareye tek başına, tam boy bak. Eksikleri toplu düzelt, tekrar bak.
5. `ses.py` içindeki OLAY ve MUZIK satırlarını yaz.
6. `bash bitir.sh 10 cikti.mp4`: ses, görüntü, birleştirme ve kapaklar birlikte çıkar. `son.jpg` resmine bak (sekiz kare ve iki kapak). Süre, 1080x1920 ve ses seviyesi çıktıda yazar. Dosya boyutu kendiliğinden 27 MB altında kalır. Ardından "Otomatik seslendirme" bölümünü uygula. 45 saniyeden uzun videoda bu komut iki dakikayı geçebilir, zaman sınırını 10 dakika ver.
7. Metinler: Instagram, TikTok, YouTube için ayrı başlık ve açıklama. YouTube başlığında `#shorts` olsun, en çok 90 karakter. Aynı anda `konusma` alanını da yaz (yukarıdaki bölüm).
8. `kapak-koy.sh` ile kapağı sesli ve sessiz videonun içine koy ("Kapak düzeni"). Panele yükle, kartı bitir. Kartı kapatmadan denetle: `konusma` bu filmin `YAZ` satırlarıyla birebir aynı mı, `assetId` sesli, `sessizId` sessiz video mu, `konusmaId` `sessizId` ile aynı mı, `ses.metin` dolu mu? (Seslendirme olmadıysa `sessizId` ve `ses` boş, `konusmaId` yeni `assetId`.)
