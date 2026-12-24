# konuşma + çok kısık efekt (kullanıcı kuralı: konuşmanın en az 20 dB altında) -> konusma.wav
import numpy as np,scipy.io.wavfile as w
SR=48000;_,v=w.read('konusma_ham.wav');_,m=w.read('mix-sesli.wav');m=m.astype(float)/32768;n=min(len(v),len(m));O=v[:n].astype(float);M=m[:n]
en=np.convolve(np.abs(O),np.ones(int(.12*SR))/int(.12*SR),'same')>.004
g=np.convolve(np.where(en,.05,.14),np.ones(int(.18*SR))/int(.18*SR),'same');M=M*(.6/np.abs(M).max()*g)[:,None]
q=np.hanning(15);M=np.stack([np.convolve(M[:,i],q/q.sum(),'same') for i in(0,1)],1)
d=lambda x:20*np.log10(np.sqrt(np.mean(x**2))+1e-9);print('konuşma %.1f dB, altındaki efekt %.1f dB'%(d(O[en]),d(M[en])))
o=M+O[:,None];o*=min(1,.9/np.abs(o).max());w.write('konusma.wav',SR,(o*32767).astype(np.int16))
