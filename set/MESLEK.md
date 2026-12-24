# Meslek videosu rehberi (yalnız kartta `arastirma` varsa)
**Hızlı merak ayrı tutulur (kullanıcı kuralı, 24 Aralık 2026).** Kartta `hizli` alanı YOKSA hızlı merakın hiçbir şeyi kullanılmaz: `HIZLI.md`, `hizli.py`, `hizli.h`, `bitir-hizli.sh`, hızlı konuşma ve saniyelik görsel ritmi. `mod: "hizli"` yazan `rules`, `examples`, `channels` ve `kutuphane` kayıtları ile `hizli` alanlı videoların `ratings`, izlenme sonuçları ve `kara` kuralları (`is` alanı o videoyu gösterir) okunmaz, ders sayılmaz. Tek istisna: kullanıcı kartın `ref` alanında o örneği kendisi seçtiyse yalnız o analiz kullanılır, anlatım yine kendi türünün rehberindeki gibidir.

Kullanıcı bu kuralları 24 Aralık 2026'da kendisi yazdı. Meslek videoları klasik ve hikâye videolarından AYRI bir türdür. Çizim, altyazı biçimi, seslendirme ve teslim için YAPIM.md geçerlidir; kanca, akış, bitiş, dersler ve kıyas için yalnız bu belge geçerlidir. İkisi çelişirse bu belge kazanır.

## Sen tarzı (zorunlu)
Kullanıcı 24 Aralık 2026'da Liman Kılavuz Kaptanı örneğini izleyip "meslekte uygula" dedi. Her yeni meslek videosu `SEN.md` tarzında yapılır; o belgeyi de baştan sona oku. Çalışan örnek: `kaynak/liman-kilavuz-kaptani/`.
- Seslendirme, kelime kelime yanan altyazı (`sen.h`), yüz tepkileri, telsiz/telefon sesi ve yapım sırası (`dizgi.py`, `bitir-sen.sh`) oradan alınır.
- `idea` kurgusu üçüncü ağızla yazılmışsa "sen"e çevrilir: "Topkafa merdivene atlar" yerine "Merdivene atlıyorsun". Yalnız kişi ve zaman değişir; bilgi, sayı, koşul ve sıra değişmez. Açılış sorusu ve bitiş cümlesi aynen kalır.
- Bilgi kuralları önce gelir: gerilim için bilgi eklenmez. Tırnaklı söz yalnız bilgi listesinde dayanağı varsa yazılır, sayısı için alt sınır yoktur.
- `SEN.md` içindeki A/B seçim kartı ve son şaşırtma burada YOKTUR; akış ve bitiş bu belgedeki gibidir. Bitişte `d_soru` kartı kullanılır.
- Ölüm ve kaza cümleleri sakin, saygılı okunur; kahkaha zemini kullanılmaz.
- Her cümle tek başına duyulduğunda anlaşılır olmalı.

## Hazır kurgu: doğrudan sahne ve animasyon
Kullanıcı kuralı, 24 Aralık 2026: "Fikir var, kurgu hazır, üretimde ayrıca kaynak araştırılmasın." Meslek fikirleri bölümünde kaynaklar araştırılmış, karşılaştırılmış ve kurgu yazılmıştır.
- Web araması yapma, kaynak linklerini açma, kanal analizi bekleme, Strateji kılavuzunu ve geçmiş video taramasını çalıştırma. Yeni fikir ya da yeni kurgu yazma.
- Klasikte 1. aşama YOKTUR. Kartı sahiplenirken doğrudan `stage: 2`, `steps: {"2": {at, note: "Sahneler çiziliyor."}}` yaz; `steps.1` yazma. `analizAt` ve `kilavuz` yazılmaz.
- `idea` cümlelerini sırasıyla sahnelere böl (sahne başına tek satır, yanında bilgi numarası), kara listeye bak, hemen `film.c` yaz. Bu bölme 2. aşamanın içindedir.
- Uzun cümle altyazıya sığmıyorsa anlamı değişmeden kısa altyazılara bölünür; bilgi, sayı ve koşul düşürülmez.
- Hikâye modunda senaryo aşaması yalnız hazır kurguyu sahnelere bölmektir.

## Bilgi (en önemli kural)
- Bütün bilgi `arastirma.bilgi` listesinden gelir. Listede olmayan olay, kişi, isim, diyalog, kaza, sayı, şart ya da sürpriz EKLENMEZ.
- `idea` metnindeki bilgiler ve sıraları korunur. Süre, listedeki kullanılmamış gerçek ayrıntılarla dolar, uydurmayla dolmaz.
- Sahne planında her altyazının yanına dayandığı bilginin numarasını yaz. Numarası olmayan altyazı çıkarılır. Yalnız açılış sorusu ve bitiş cümlesi numarasızdır.
- Araştırmada eksik ya da çelişkili olan şey açıkça söylenir: "Net veri yok", "Bölgeden bölgeye değişiyor".
- Topkafa ("sen") yalnız o işi yapan kişinin yerine geçer. Gerçek kişinin adı yazılmaz, yüzü çizilmez. Acı olay saygıyla, şakasız anlatılır.

## Akış (dört bölüm, sırası değişmez)
1. **Açılış, 0-4 sn:** ilk cümle mesleği söyler ve "ne kadar kazanıyor?" diye sorar. Örnek: "Sualtı kaynakçısı ne kadar kazanıyor?" Cevap burada VERİLMEZ, ardından işin en çarpıcı gerçeği gelir.
2. **İş ve zorluğu, sürenin yarısından çoğu:** gün nasıl geçer, ne yapılır. Zorluk "yorucu" diye geçiştirilmez; fiziksel yük, saat, stres, müşteri ya da saha riski, giriş maliyeti, eğitim süresi gibi en az üç somut şeyle gösterilir. "Herkes yapar", "sıfır risk" gibi sözler yasaktır.
3. **Kazanç, sona yakın:** iş anlatıldıktan SONRA söylenir. Tek kesin rakam verilmez, aralık verilir. Ülke ya da şehir, yıl, net ya da brüt, giriş ya da kıdemli olduğu söylenir ya da rakamın altında küçük yazıyla gösterilir. Kaynak net mi brüt mü demiyorsa öyle yazılır. Prim, yemek, bahşiş, vardiya farkı, vergi ve sigorta bilgisi varsa kısaca eklenir.
4. **Kapanış:** bu türe özel tek bir bitiş cümlesi. `idea` hangisiyle bitiyorsa o kullanılır:
   - "Sen olsan bu işi yapar mıydın? Yorumlara yaz."
   - "Maaşı nasıl buldun? Yorumlara yaz."
   - "Bu iş sana göre mi? Yorumlara yaz."
   Sorudan sonra yeni olay gelmez. Son kare ilk kareye bağlanabilir ama yeni bilgi söylenmez.

## Animasyon (bu türde ağırlık animasyondadır)
YAPIM.md "Animasyon kütüphanesi" bölümündeki altı mod burada `isFikri` kartındaki gibi kullanılır: 4-8 klip. Hepsini değil, bilgiye uyanları seç, aynı mod en çok 2 kez.
- Açılış: `telefon` (iş ilanı ya da çağrı) veya `dunya` (işin yapıldığı yerler).
- İşin akışı: `harita` (gidilen yol), `hologram` (çalışılan yer, tehlikeli nokta).
- Zorluk ve alet: `parca` (aletin ya da giysinin katmanları).
- Kazanç anı: `para`. Adımlar aralığın alt ve üst ucudur, sayı altyazıyla aynıdır.
- Kapanış setteki mekânda, Topkafa büyükken geçer.
- Ekranda aynı anda altyazı dışında en çok bir büyük rakam ve bir kısa etiket durur. Maaş aralığı, saat ve kritik şart söylendiği anda büyük ve net görünür, sonra kaybolur.
- Klipteki yazı ve sayılar da bilgi listesinden gelir. Listede olmayan yer, tutar ya da bildirim yazılmaz.

## Yasal ve etik sınır
- Kayıt dışı çalışma, vergi kaçırma ya da yasa dışı kazanç "ek gelir" gibi gösterilmez.
- Ehliyet, belge ya da şirket kurma gerekiyorsa güncel şart ve yılı söylenir. Kesin hukuk ya da para öğüdü verilmez.
- Tehlikeli işin yöntemi öğretilmez.

## Ayrı tutulan şeyler
- Bu türün deposu paneldeki `meslek` koleksiyonudur: `arsiv-*` araştırmalar, `ders-*` yalnız meslek videolarından çıkan dersler, `kurallar`. Klasik ve hikâye videoları bu koleksiyonu OKUMAZ; meslek videosunun kancası ve bitişi onlarda kullanılmaz.
- Üretim sırasında ders taraması yapılmaz. Yalnız paneldeki `meslek/ders-*` kayıtları varsa okunur ve sahnelemede uygulanır. `kutuphane` kayıtları burada kullanılmaz.
- Başarı yalnız öteki meslek videolarının ortancasıyla kıyaslanır, aynı uygulama içinde. Beşten az meslek videosu varsa kıyas yapma, "zayıf" ya da "başarısız" deme.
- YAPIM.md içindeki "Kurgu" açılış ve sürpriz son kuralları, "Top Kafa algoritması" karar ve döngü zorunluluğu, "sorudan sonra son şaşırtma" kuralı bu türde GEÇERSİZDİR. Kara liste ve `rules` kayıtları geçerlidir.

## Kapak
YAPIM.md "Kapak düzeni" bölümü, `"tur":"meslek"`. Kapakta meslek adı ve "NE KADAR KAZANIYOR?" yazar, rakam yazmaz. Sahne: Topkafa o işin kıyafetiyle, işin en çarpıcı anında.

## Teslim
- Karta `kaynaklar` [{ad, url}] yaz, YouTube açıklamasının sonuna "Kaynak: ..." ekle. Kazanç için yıl ve yer açıklamada da geçer. "Hikâye kurgudur" yazma.
- Başlıkta tek kesin maaş rakamı verilmez.
- Karta `algoritma` yerine `meslekPlan` [{altyazi, no}] yaz: her altyazının dayandığı bilgi numaraları.
