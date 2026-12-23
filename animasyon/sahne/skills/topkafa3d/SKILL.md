# topkafa3d: 3 boyutlu Topkafa

Kullanıcı 23 Aralık 2026'da 3 boyutlu görüntüleri beğendi; özellikle iş fikri videolarında kullanılır. `template.html` 15 saniyelik çalışan örnektir (simitle alışveriş yapılan mahalle).

1. `template.html` dosyasını `ani/<ad>.html` olarak kopyala. `SAHNE:` satırına kadar olan yere (çizim kiti ve 3 boyutlu Topkafa) dokunma, altını kendi hikâyenle yaz. Örnek mahalle, dükkân ve olay aynen kullanılmaz.
2. `ani/<ad>.json`: `{"template": "<ad>.html", "sure": 4}`. Bakmak için `python3 ../depo/animasyon/sahne/skills/topkafa3d/build.py ani/<ad>.json --snap 0.5,2,3.5`, sonra aynısı `--snap` olmadan.
3. Çizim hızı: 1 saniyelik görüntü ~29 saniye (15 saniye ~7 dakika). Arka planda çiz.

## Parçalar
- `kisi({kafa, ceket, pant, sac, sapka: 'kasket'|'asci'|'yazma', onluk, R, yanak, boy})` kişi yapar. Boş çağrı `kisi()` Topkafa'dır; rengini değiştirme.
- `poz(K, {...POSES.stand(t), x, z, yaw, head: [eğ, dön, yatır]}, yüz)`. Yüzler: `gul mutlu sok uzgun dusun kurnaz`. Hazır pozlar kitte: stand run cheer panic point shrug crouch... Kol: `armR: [öne, yana, dirsek]`. Eldeki eşya `K.elR` / `K.elL` grubuna eklenir.
- `dukkan(x, ad, renk, tente, ic)`, `levha`, `yaziDoku` (Türkçe yazılı tabela), `simit`, `makeStreet`, `PROPS.house/tree/cloud/desk/shelf...`, `makeRoom` (iç mekân), `block/ball/tube/lathe` ile yeni eşya.
- `isikAyar(gece, aksam, ates)` gündüz, gece, akşam. Işık patlarsa `ates` değerini düşür (gece 60, akşam 25 iyi).
- Çok sayıda eşya `InstancedMesh` ile. Her şey yalnız `t`'ye bağlı, `Math.random` yok.

## Kadraj
Dikey ekran dardır: iki kişi arası en çok 6.5 birim, kamera z 13-15, `fov` 50. Yüzler ekranın ortasında, altyazı bacakların üstüne gelir. Tabela ve yüz kenardan kesilmesin.
