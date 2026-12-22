# 20 günden eski ve kullanılmayan dosyaları siler. Depo klasöründe çalıştırılır.
# kullanım: python3 set/temizle.py kullanilan.txt [--sil]
#   kullanilan.txt: her satırda kullanılan bir dosya adı ya da klasör yolu (örnek: video.mp4, kaynak/sakin-acma)
#   --sil yoksa yalnız listeler. Dokunduğu yerler: kökteki mp4/jpg, testler/, kaynak/. set/ klasörüne ve README'ye asla dokunmaz.
import subprocess,sys,time,re
GUN=20
def g(*a):return subprocess.run(['git','-c','core.quotepath=off',*a],capture_output=True,text=True,check=True).stdout
kul={x.strip().strip('/') for x in open(sys.argv[1],encoding='utf-8') if x.strip()}
if not kul:sys.exit('Kullanılan dosya listesi boş. Güvenlik için hiçbir şey silinmedi.')
if g('rev-parse','--is-shallow-repository').strip()=='true':sys.exit('Tarihler eksik (shallow). Hiçbir şey silinmedi.')
hep=g('ls-tree','-r','--name-only','HEAD').splitlines();simdi=float(__import__('os').environ.get('SIMDI',time.time()))
def yas(p):return (simdi-int(g('log','-1','--format=%ct','--',p)))/86400
aday=[p for p in hep if re.fullmatch(r'[^/]+\.(mp4|jpg)',p) or p.startswith(('testler/','kaynak/'))]
def korunur(p):return p in kul or any(p.startswith(k+'/') for k in kul)
sil=[p for p in aday if not korunur(p) and yas(p)>GUN]
print('Silinecek:' if sil else 'Silinecek dosya yok.');[print(' ',p,'%.0f gün'%yas(p)) for p in sil]
if sil and '--sil' in sys.argv:
    subprocess.run(['git','rm','-q','--cached','--sparse','--',*sil],check=True);print(len(sil),'dosya silinmek üzere hazırlandı, commit ve push gerekir.')
