// Google yazı tiplerinin yerine geçer: aynı harfler npm paketinden gelir (internet gerekmez) ve Türkçe ı İ ş ğ harfleri de yüklenir.
import { continueRender, delayRender } from "remotion";
export const yap = (ad: string, agirliklar: number[]) => (stil = "normal", o: { weights?: string[] } = {}) => {
  if (typeof document !== "undefined") {
    const k = delayRender(`yazı tipi: ${ad}`);
    const w = (o.weights ?? ["400"]).map(Number).filter((x) => agirliklar.includes(x));
    Promise.all((w.length ? w : [agirliklar[0]]).map((x) => document.fonts.load(`${stil} ${x} 40px "${ad}"`, "aAıİşŞğĞ0"))).finally(() => continueRender(k));
  }
  return { fontFamily: `"${ad}"`, fonts: {}, unicodeRanges: {}, waitUntilDone: () => Promise.resolve(undefined) };
};
