# SEN TARZI: seslendirme, altyazı ve tepki (bütün modlar)
**Hızlı merak ayrı tutulur (kullanıcı kuralı, 24 Aralık 2026).** Kartta `hizli` alanı YOKSA hızlı merakın hiçbir şeyi kullanılmaz: `HIZLI.md`, `hizli.py`, `hizli.h`, `bitir-hizli.sh`, hızlı konuşma ve saniyelik görsel ritmi. `mod: "hizli"` yazan `rules`, `examples`, `channels` ve `kutuphane` kayıtları ile `hizli` alanlı videoların `ratings`, izlenme sonuçları ve `kara` kuralları (`is` alanı o videoyu gösterir) okunmaz, ders sayılmaz. Tek istisna: kullanıcı kartın `ref` alanında o örneği kendisi seçtiyse yalnız o analiz kullanılır, anlatım yine kendi türünün rehberindeki gibidir.
Kullanıcı 24 Aralık 2026'da örnek videoyu izleyip "çok güzel oldu, aynen uygula, bundan sonra klasik mod ve hikâyede bu tarz seslendirmeler istiyorum" dedi. Aynı gün meslek örneğini de beğenip "meslekte uygula" dedi. Ardından "iş fikrine de uygula" dedi. Her yeni Klasik, Hikâye, Meslek ve İş fikri videosunda ZORUNLUDUR. Çalışan örnek: `kaynak/bankta-calan-telefon/`.
Meslek (`arastirma`) kartlarında bilgi, akış ve bitiş için `MESLEK.md` önce gelir.
YAPIM.md ile çelişirse bu belge kazanır. Hızlı merak (`hizli`) kartlarında `HIZLI.md` önce gelir: konuşma hızlıdır, A/B kartı yoktur.

## Anlatım
- Bütün hikâye şimdiki zamanda ve izleyiciye "sen" diyerek anlatılır: "Kapı çalıyor. Açıyorsun. Adam sana bir zarf veriyor." Topkafa "sen"dir, adı anlatımda geçmez.
- "Sen, sana, seni, senin" dönüm noktalarında kullanılır, her cümleye doldurulmaz.
- Cümleler 1-6 kelime, sade ve ilk duyuşta anlaşılır. Tek başına duyulduğunda anlaşılmayan cümle yazılmaz.
- Karakterlerin sözü tırnak içindedir, videoda 4-8 tane, her karakterin tonu ayrı.
- Kullanıcının kendi yazdığı hazır metin, `bolum.senaryo` ve üçüncü ağızla başlamış dizi kendi kişisini korur; seslendirme, altyazı ve tepki kuralları onlarda da geçerlidir.
- Açılış: ilk 5 saniyede yarım kalmış bir olay. Sona yakın "Sen olsan ...?" ve A/B seçimi (iki resimli kart, YORUMA YAZ). Ardından açılışa bağlanan son şaşırtma. Dizinin yarım kalan bölümünde de seçim kartı olur.

## Ses tonu
- Anlatıcı alçak ve yakındır: low, hushed storyteller. Merakta yavaşlar, tehlikede fısıldar, şokta ani ve canlı olur (gasps in shock), kararda ciddileşir (direct, close, serious).
- Her satırın `isaret`i sahnedeki duyguya göre ayrı yazılır, art arda aynısı olmaz. Hiçbir video baştan sona tek tonda okunmaz.
- Telefondan ya da telsizden gelen söz `"ses":"telefon"` / `"telsiz"` ile işlenir.
- Nefes: normal 0.35-0.5 sn, dönümden önce 0.7-1 sn, seçim kartından sonra 1.3 sn (`bos`).
- Müzik yok. Efekt konuşmanın en az 20 dB altında (`karistir.py` bunu kendisi yapar, yükseltme).

## Altyazı
- Cümle beyazdır, söylenen kelime sesle aynı anda sarı yanar (`sen.h`, `soz(c,t)`). Kilit sözü `*` ile işaretleme bu tarzda yoktur.
- Kelime saniyeleri tahmin edilmez, dökümden gelir.

## Tepki
- Her önemli olaydan sonra yüz tepkisi: yakınlaşma, büyüyen göz, açılan ağız, ter damlası, titreme (`h_sasir`, `d_sok`). Kahkahada sarı, şokta kırmızı zemin kısa süre.
- En az üç sahne izleyicinin gözünden olur (elde telefon, uzanan el, omuz üstü).

## Klasikte yapım sırası (ses videodan ÖNCE gelir)
1. `satir.json` yaz: her satır bir sahnedir. `python3 dizgi.py metin` ses metnini ve harf sayısını verir. Konuşma saniyede yaklaşık 12 harf okunur; 60 saniyelik video için en az 620 harf (işaretler hariç).
2. Hakka bak (`account_get_usage`: metin + 200 kadar döküm). Kartın hâlâ geçerli olduğunu yeniden oku. `creative_create_flow`, sonra `creative_generate_speech` BİR kez (eleven_v4, Emrullah, generations_count 1). Dönen node_id ile `creative_transcribe_audio` BİR kez (eleven_scribe_v1, connect_from [node_id]).
3. `creative_get_flow_run_status` bitince ses adresini `ses.mp3`, dökümün `words_download_url` adresini `words.json` olarak indir. Adresleri hiçbir yere yazma.
4. `python3 dizgi.py`: `zaman.h`, `yazi.json`, `konusma_ham.wav`. "UYARI" çıkarsa o satırın sesini kontrol et.
5. `film.c`: `#include "sen.h"` ve `"zaman.h"`; sahneler LS[i] ile başlar, `yazi()` yerine `soz(c,t)`. Kareler, çizim ve denetim YAPIM.md gibi.
6. `olay.json` ({"olay":[[sn,ad,güç,yön]],"muzik":"yok"}) yaz, sonra `bash bitir-sen.sh cikti-sesli.mp4 cikti-sessiz.mp4` (80 saniyelik video yaklaşık 2 dakika, zaman sınırını 10 dakika ver). `son.jpg` resmine bak. `sesli.sh` ve `bitir.sh` bu yolda kullanılmaz.
7. `konusma` listesi `yazi.json` satırlarıdır; `kaynak/<ad>/` içine `satir.json`, `words.json`, `ses.mp3`, `yazi.json`, `olay.json`, `film.c`, `kapak.json` gider. Kapaklar YAPIM.md "Kapak düzeni" bölümüne göre, `kapak.json` 6. adımdan önce yazılır.
Döküm alınamazsa: altyazı `altyazi()` ile, birleştirme `sesli.sh` ile eski yoldan yapılır; anlatım, ton ve tepki kuralları yine geçerlidir. log alanında söylenir.

## İş fikri videolarında (kartta `isFikri`)
- `idea` kurgusu üçüncü ağızla yazılmışsa "sen"e çevrilir: "Topkafa sabunu kalıba döker" yerine "Sabunu kalıba döküyorsun". Yalnız kişi ve zaman değişir; bilgi, sayı, koşul, olay ve sıra değişmez. İşi kuran kişi gerçek, adı geçen biriyse o "sen" yapılmaz, üçüncü ağızda kalır.
- Kanca ve bitiş `idea` metnindeki gibidir. A/B seçim kartı ve son şaşırtma yalnız `idea` içinde varsa yapılır, sonradan eklenmez.
- Gerilim için bilgi, kazanç rakamı ya da vaat eklenmez. Tırnaklı söz yalnız `idea` içindeki olayı söyler, sayısı için alt sınır yoktur.
- Animasyon modları YAPIM.md "Animasyon kütüphanesi" bölümündeki gibi 4-8 sahnede kullanılır.

## Hikâye modunda
Anlatım, ton ve tepki aynıdır. Ses zaten önce üretilir; ardından döküm alınıp `words.json` çalışma klasörüne konur. `hikaye/kur.py` dosyayı görünce söylenen kelimeyi kendisi sarı yakar. `plan.json` içinde `*` kullanılmaz.
