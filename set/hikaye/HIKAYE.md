# HİKÂYE MODU (kartta `tur`: "hikayeModu")
Kullanıcının en önem verdiği mod. Klasik videodan tamamen ayrı üretilir: sahneleri Leonardo çizer VE canlandırır; `film.c`, `mekan.h`, `esya.h`, `hareket.h`, `bitir.sh`, `iskelet.c` KULLANILMAZ. Leonardo'nun resmi ve videosu, aşağıdaki skill yalnız bu modda kullanılır.
YAPIM.md içinden geçerli olanlar: analiz kapısı (0), hafıza, strateji kılavuzu, Top Kafa algoritması, altyazı kuralları (söylenen kelime sarı yanar, `*` kullanılmaz), konuşma metni, otomatik seslendirme, dizi bölümü (senaryo, numara ve eski bölüme yazmama kuralları), değişmez kurallar, süre damgaları. Süre sınırları bölümü bu modda geçerli değildir.

**Seslendirme, "sen" anlatımı, altyazı ve tepkiler `../SEN.md` belgesine göredir; baştan sona oku.** Çelişirse o kazanır (kullanıcı kuralı, 24 Aralık 2026).

## Kara liste (ilk iş, atlanamaz)
Paneldeki `rules` kayıtlarında `kara: true` olanlar, kullanıcının düşük puan verdiği işlerdeki yöntemlerdir. Bir daha kullanılmaz.
1. Fikirden önce hepsini oku. `ratings` içindeki `gelisim.yap` maddelerini de oku, bunlar istenenlerdir.
2. Sahne planı bitince planı kara listeyle madde madde karşılaştır. Benzeyen sahneyi, şakayı ya da sonu değiştir.
3. Önizleme karelerinde bir kez daha bak. Kara listedeki bir yöntem görünüyorsa render alma, düzelt.

## Skill
Kullanıcının `topkafaai-senaryo` skill'i (Skill aracında `anthropic-skills:topkafaai-senaryo`) listedeyse 1. aşamada yükle; hikâye yapısı, plan çeşitliliği, ışık ve renk, beden dili sözlüğü, süreklilik ve hareket promptu kurallarını uygula. Çelişirse BU belge geçerlidir:
- Soru sorulmaz. Kart cevaptır: `hikaye.metin`, `hikaye.ton` ve `hikaye.tonNot` (kullanıcının kendi anlatım isteği, önce gelir), `seconds`, format her zaman dikey 9:16.
- Skill'deki karakter kitabı KULLANILMAZ, başka kanalın karakterleridir. Başrol her zaman Topkafa. Yan karakterler özgün tasarlanır.
- Topkafa'nın ağzı ve pembe yanağı vardır; "yüz boş kalır" kuralı onun için geçersizdir.
- Kartta `arastirma` varsa meslek videosudur: `../MESLEK.md` belgesinin bilgi, akış, kazanç, bitiş ve yasal sınır kuralları bu belgeden önce gelir (altı animasyon modu hikâye modunda yine kullanılmaz). Kartta `arastirma` yoksa o belge okunmaz.
- Süreleri ses belirler, kelime tahmini değil. Dosya, SRT, tablo çıktısı verilmez.
Kullanıcı yeni hikâye skill'i eklerse adı buraya yazılır; yalnız burada kullanılır.

### Skill'den alınan öz (skill yüklenemese de geçerlidir)
- **Anlatım kişisi:** hikâye "olsaydın" biçimindeyse ya da tarihte gündelik hayatı anlatıyorsa izleyiciye "sen" denir ("Çantanı omzuna attın."), Topkafa "sen"dir. Dizi bölümleri ve kullanıcının hazır metni kendi kişisini korur.
- **Yapı:** açılış (yeri hemen anlatan plan) > neden başladın > yeni düzen, gündelik somut ayrıntı (eşya, yemek, iş) > kırılma > çözülme > kapanış ve seyirciye "Sen olsaydın ... mıydın?" sorusu. 20 saniyede yalnız açılış, kırılma, kapanış. Mizah abartıdan değil somut ayrıntıdan gelir.
- **Kısa karakter kartı** (1. aşamada kendine yaz): iş, istek, bir huy, tek aksesuar. Huy en az iki sahnede görünsün.
- **Beden dili:** umut baş yukarıda, dik duruş; endişe eller önde kenetli; üzüntü omuzlar düşük, bakış yere; korku gövde geride, eller göğüste; öfke yumruk, gövde önde; sevinç kollar açık; gurur eller belde; utanç baş eğik, şapkası elinde; merak öne eğilmiş; yalnızlık küçük figür, geniş boş yer. İsteğe duygu adı değil bu hareket yazılır. Aynı duruş art arda gelmez.
- **Işık:** gündüz ve umut parlak mavi, canlı yeşil; gece lacivert ve pencerede sıcak sarı; geçiş turuncu-pembe gün batımı; ev içi sıcak amber; baskı ve korku soğuk mavi, tek ışık. Bütün videoya tek palet uygulanmaz.
- **Süreler düzensiz:** kimi sahne 3, kimi 5 saniye. Ağır sahnede daha çok görüntü. Zamanın geçtiği mekândaki değişimle gösterilir (boş arsa, temel, bitmiş ev).
- **Açıklama metni:** önce "sen" diye başlayan kanca, sonra videodaki ayrıntılar, soru ve yorum daveti. Tarih hikâyesinde bir cümle: sadeleştirilmiş, mizahi bir anlatımdır.

## Hak sınırı
Kart gönderilirken kullanıcı `hikaye.hakTahmini` sayısını gördü. Toplam harcama bunun en çok 1.25 katıdır. Kullanıcı en uygun fiyatlı yolu istedi; aynı sahneyle denendi, kalite yetti. Resim: `bytedance/seedream-5.0-flash`, 20 hak. Canlandırma: `seedance-1.0-pro-fast`, 480x864, 4 saniye, 40 hak. Sahne başına 60. İlk resim ve ilk klip gönderilmeden önce `get_generation_cost` ile fiyata bak (hak harcamaz); fiyat bu sayıların 1.3 katını geçmişse dur, "Olmazsa" bölümü. Başka model, daha uzun klip, daha yüksek çözünürlük, büyütme, Leonardo sesi ya da agent kullanılmaz. Her çağrının `cost` cevabını topla. Hak satın alınmaz.

## Aşamalar
Her aşamadan ve her ücretli gönderimden önce kartı yeniden oku; silindi, iptal ya da durduruldu ise hemen bırak.
**1 Senaryo ve sahneler.** `hikaye.hazir` true ise metin kullanıcınındır: hikâyesi, sırası ve anlamı değişmez; yalnız altyazıya bölünür, süreye sığmıyorsa en az kesintiyle kısaltılır ve log alanında söylenir. Hikâye en az 60 saniyedir; metin süreyi doldurmuyorsa (kısa videodan alınmışsa) sırası ve sonu korunur, aralara hikâyeyi büyüten yeni olaylar eklenir, bekletme ve tekrar yapılmaz, log alanında söylenir. False ise senaryoyu sen yaz. `bolum.senaryo` doluysa altyazılar aynen odur. Sahne sayısı `seconds` / 4 (yukarı yuvarla), her sahnede 1-2 altyazı, toplam harf saniyede en çok 11. Kurgu: 0-4 sn en ilginç an, sonra olay sırayla, sona yakın dönüm, son sahnede soru kartı (dizinin yarım kalan bölümünde ve karar hikâyesinde). Tarihte bilmediğin ayrıntıyı uydurma; belli yıl ve olay varsa iki kaynaktan doğrula. Sonra her sahne için yaz: plan (geniş, orta, yakın, omuz üstü, el, eşya, yukarıdan; art arda aynı plan yok), yer, ışık, Topkafa'nın BAŞLANGIÇ duruşu, 1-2 hareket. steps.1 notu: hikâyenin tek cümlesi.
**2 Leonardo resimleri.** Yan karakter varsa önce hepsi tek resimde yan yana düz zeminde çizilir (karakter resmi) ve sonraki sahnelerde ikinci referans olur. Sonra bütün sahne resimlerini aynı adımda gönder:
`{"model":"bytedance/seedream-5.0-flash","parameters":{"width":1152,"height":2048,"quantity":1,"guidances":{"image_reference":[{"image":{"type":"URL","url":"https://raw.githubusercontent.com/akgulhakkix61-oss/topkafa-videolar/main/set/hikaye/topkafa-ref.jpg"}}]},"prompt":"..."}}`
İstek kalıbı (İngilizce, sırayla, her sahnede tam):
1. `Vertical 9:16 full-bleed illustration, one single scene. Simple 2D hand-drawn cartoon character on a richly detailed painterly background with visible brush texture.`
2. `The main character is exactly the character from the first reference image (the same person shown in three poses, draw him ONCE): big perfectly round plain cream-white head almost half of his height, two black oval eyes with a small white highlight, soft pink cheeks, one simple small line mouth, no hair, no ears, no nose, no eyebrows, navy blue jacket with two yellow buttons, white shirt, dark grey trousers, short legs, round white mitten hands.` + hikâyeye uygun TEK sabit aksesuar (şapka, çanta, atkı); her sahnede aynı kelimelerle. Yalnız el ya da eşya planında karakter tarifi yerine `his round white mitten hands and navy sleeves`.
3. Plan, duruş (duygu adı yazma, bedeni anlat), eylem. Karakter yatayda ortada, yüzü ekranın üst yarısında, ayakları ya da beli altta: altyazı y 1190-1610 bandına gelir, yüz ve elindeki önemli eşya orada OLMAZ.
4. Yer: aynı mekân her seferinde aynı sabit tarifle. Dönemi anlatan en az bir öğe. Işık ve iki ana renk. Geçmişte geçiyorsa `no modern objects, no electric poles`.
5. `No text, no letters, no numbers, no watermark, no extra people.`
Soru kartlı son sahnede karakter ekranın ALT yarısında, üst yarı sade gökyüzü ya da duvar olur (kart yüzü kapatmasın): `character small in the lower half, large empty calm area in the upper half`.
Sonuç `get_generation`; indir: `curl -fsS -o re/N.jpg "<adres>"` (adres cdn.leonardo.ai). Adresi canlandırma için sakla.
**3 Resim denetimi.** Her resme TEK TEK, tam boy bak: kafa yuvarlak ve beyaz mı, Topkafa bir tane mi, ceket ve aksesuar aynı mı, el ve kol doğru mu, yazı ya da yabancı eşya var mı, sahne senaryoyu anlatıyor mu, öncekiyle aynı dünyadan mı? Kusurlu resmi, kusuru söyleyen istekle bir kez yeniden çizdir. İlk dört resmi 540 genişlikte `frameIds` olarak panele yükle. Bu denetim geçmeden canlandırma yok: canlandırma pahalıdır.
**4** yok, atlanır. Doğrudan 5'e geç.
**5 Canlandırma.** Önce SES: YAPIM.md "Otomatik seslendirme" 1-3. maddelerle `ses.mp3` üret (bu modda ses, videodan önce gelir; süreleri o belirler). `hikaye.ton` ses tonuna yansır. Ardından bir kez `creative_transcribe_audio` ile döküm al, `words.json` olarak kaydet (SEN.md). Sonra bütün sahneleri gönder:
`{"model":"seedance-1.0-pro-fast","parameters":{"width":480,"height":864,"duration":4,"quantity":1,"prompt_enhance":"OFF","guidances":{"start_frame":[{"image":{"type":"URL","url":"<sahne resminin cdn adresi>"}}]},"prompt":"..."}}`
Hareket isteği: `2D cartoon animation, 9:16. <Very slow gentle push-in | static camera | slow pull-back>. 0-2s: <tek beden hareketi>. 2-4s: <ikinci hareket>, then holds still.` + çevrede yaşayan 2-3 şey (ışık, duman, su, kumaş, yaprak, kar) + `The character design never changes: perfectly round plain cream-white head, two black oval eyes, pink cheeks, one small simple line mouth, no nose, no eyebrows, no hair, no teeth, no talking. Clothing, colors, hands and background stay the same. Flat hand-drawn cartoon style.`
Duygu adı YAZMA (surprise, sad, angry): model kaş çiziyor. Beden söyle: omuzları kalkar, geri çekilir, başı hafif eğilir. `leans back` da kaş çizdirebiliyor, yerine `straightens up` ya da `takes a small step` yaz. Baş dönmesin, arkasını dönmesin, elden ele eşya geçmesin. Art arda aynı kamera yok.
İndir `kl/N.mp4`; her klipten 5 kare çıkarıp yan yana bak. Yüz bozulduysa, ikinci kafa ya da fazla kol çıktıysa daha az hareketle bir kez yeniden. Hak sınırı dolduysa klibin temiz kısmını kullan; hiç kullanılamıyorsa resimden yavaş yakınlaşan klip yap: `ffmpeg -loop 1 -i re/N.jpg -vf "scale=1440:-2,zoompan=z='1+0.0006*on':d=120:x='iw/2-iw/zoom/2':y='ih/2-ih/zoom/2':s=1080x1920:fps=30" -t 4 kl/N.mp4` ve logda söyle.
steps.5 notunu ilerledikçe yaz ("4. sahne canlandı, 2 sahne kaldı.").
**6 Seslendirme ve kurgu.** Çalışma klasörü `set/` kopyasıdır; `kl/`, `re/`, `ses.mp3` onun içinde durur. `plan.json` yaz (biçimi `hikaye/kur.py` başında) ve çalıştır: `python3 hikaye/kur.py plan.json ses.mp3 cikti-sesli.mp4 cikti.mp4` (ses yoksa ikinci değer `yok`). Betik sahne sürelerini sesten çıkarır, altyazı, bölüm etiketi, soru kartı, efektler ve kapakları ekler. `sesli.sh` komutunu ayrıca çalıştırma, betik çağırır. "HATA ... sığmıyor" derse altyazı kısaltılmaz, `sure` en çok 4 saniye uzatılır ve kartın `seconds` alanı düzeltilir. "UYARI ... uzun" derse o sahnenin cümlesini komşu sahneye kaydır ya da `klip` alanına iki klip ver. Efekt: sahne başına en çok 1, hafif (güç 0.4-0.7); karakter sesleri (s_...) ve müzik yok. `son.jpg` resmine bak: altyazı yüzü kapatıyor mu, kapak okunuyor mu, son sahnede kart yüzü örtüyor mu?
**7 Kapak ve metinler.** YAPIM.md 7. adım. Kapaklar YAPIM.md "Kapak düzeni" bölümüne göre: `kur.py` çalışmadan önce `kapak.json` yaz (`resim`: `re/N.jpg`), sonra `kapaklar.jpg` resmine bak. `kapak.json` da `kaynak/<ad>/` içine gider. `konusma` listesi `yazi.json` sürelerinden yazılır.
**8 Bitiş.** Görev metnindeki 10 ve 11. adımlar; `kaynak/<ad>/` içine `film.c` yerine `plan.json`, `ses.py`, `ses.mp3`, `yazi.json`, sahne resimleri `re/*.jpg`, varsa `karakter.jpg` ve `istekler.json` (sahne, resim isteği, hareket isteği) gider; klipler `kl/*.mp4` da gider ki düzeltmede yeniden hak harcanmasın. `mekan` alanına yerler yazılır. log: "Hikâye modu. Leonardo <n> hak, ElevenLabs <n> hak."

## Dizide süreklilik
`onceki` kartın `kaynak` klasöründe `istekler.json` varsa sabit karakter ve mekân tarifleri AYNEN oradan alınır, `karakter.jpg` ikinci referans olur. Önceki bölüm klasik videoysa: mp4 dosyasından yan karakterlerin göründüğü en temiz kareyi çıkar, `kaynak/<yeni ad>/onceki-kare.jpg` olarak depoya gönder ve raw adresini yalnız karakter resmini çizdirirken referans ver; kılık ve renkler aynı kalsın, çizim hikâye modu tarzında olsun.

## Beğenilen videodan hikâye (`hikaye.kaynakVideo` dolu)
Kullanıcı hazır bir videosunun hikâyesini bu modda baştan yaptırıyor. `kaynakVideo` o videonun kart kimliğidir; YALNIZ okunur, kartına, dosyasına ve paylaşımına dokunulmaz. `hikaye.metin` onun altyazılarıdır: sıra ve anlam aynı kalır, vurgu işaretlerini sen koyarsın. `konusma` alanından `duygu` ve `isaret`, `mekan` alanından yerler alınır; mp4 dosyasının karelerine bakıp olayları ve yan karakterleri tanı, sonra "Dizide süreklilik" bölümündeki gibi hikâye modu tarzında yeniden çiz. Sahne düzeni, kapak ve başlık eskisinden farklı olsun. Kart bir dizinin bölümüyse ("bolum" dolu, `onceki` dolu) ama hikâye başka videodansa, hikâye olduğu gibi anlatılır; önceki bölümden yalnız Topkafa'nın aksesuarı ve bölüm etiketi alınır, araya uydurma bağ yazılmaz.

## Düzeltme isteği
`istekler.json` ve klipler `kaynak` klasöründen alınır. Yalnız istenen sahne yeniden çizilir ya da canlandırılır; ötekilere ve sese dokunulmaz. Harcanacak hak, değişen sahne başına en çok 90.

## Olmazsa
Leonardo bağlantısı, izin ya da hak yoksa video KLASİK biçimde yapılmaz. stopped true yap; log ve activity: "Hikâye modu için Leonardo hakkı yetmedi." ya da gerçek sebep. Çizilen resimleri `kaynak/<ad>/` içine gönder ve kartın `kaynak` alanını yaz; kart yeniden başlatılınca oradan devam et. Ses olmazsa video sessiz bitirilir.
