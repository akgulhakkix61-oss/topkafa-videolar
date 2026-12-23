// stil: hologram | murekkep | karadelik | tepe | neon | parcacik. sure: saniye (döngü bu sürede kapanır).
window.AYAR = {
  stil: 'hologram', sure: 5, renk: '#5CE1FF',
  // hologram: parcalar listesi. tip kutu [en,boy,derinlik] | silindir [yarıçap,boy] | halka [yarıçap,kalınlık] | kure [yarıçap]; yer [x,y,z] (y yukarı, 100 = yaklaşık 200 piksel); don derece [x,y,z]
  parcalar: [{ tip: 'silindir', olcu: [90, 26], yer: [0, -110, 0] }, { tip: 'silindir', olcu: [16, 150], yer: [0, -20, 0] }, { tip: 'halka', olcu: [92, 12], yer: [0, 105, 0], don: [90, 0, 0] }, { tip: 'kure', olcu: [34], yer: [0, 105, 0] }],
  etiketler: [['eski bir pusula', 92, 130, 0], ['kilitli gövde', -90, -110, 0]],
  // parcacik: yazi. neon: basla (geri sayım, saniye). tepe: degerler, birim
  yazi: 'DUR!', basla: 5, degerler: [10, 25, 70, 100], birim: '%',
};
