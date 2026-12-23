// 9 dikey stil (1080x1920, 5 sn). Örnek yazılar İngilizcedir: src/films içine kopyala, bütün yazıları Türkçe yaz.
import type React from "react";
import { AppMockup } from "./AppMockup";
import { Headline } from "./Headline";
import { InkWash } from "./InkWash";
import { MapRoute } from "./MapRoute";
import { PaperDesk } from "./PaperDesk";
import { ScreenZoom } from "./ScreenZoom";
import { StatChart } from "./StatChart";
import { Teardown } from "./Teardown";
import { Timeline } from "./Timeline";

export const REEL: { id: string; component: React.FC<any>; props: Record<string, unknown> }[] = [
  { id: "telefon-uygulama", component: AppMockup, props: {} },
  { id: "gazete-haberi", component: Headline, props: {} },
  { id: "murekkep-manzara", component: InkWash, props: { title1: "Işığın", title2: "Peşinde", subtitle: "bir dağ köyü hikâyesi", chapter: "I" } },
  { id: "sehir-rotasi", component: MapRoute, props: { place: "Çınaraltı Fırın", minutes: 9, distance: "2,8 km" } },
  { id: "kanit-masasi", component: PaperDesk, props: {} },
  { id: "ekran-yakinlastirma", component: ScreenZoom, props: {} },
  { id: "sayi-grafigi", component: StatChart, props: {} },
  { id: "parcalarina-ayir", component: Teardown, props: { title: "KLAVYE", spec: "75%" } },
  { id: "zaman-cizelgesi", component: Timeline, props: {} },
];
