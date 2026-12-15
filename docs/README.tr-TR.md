# ZFO Viewer

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

ZFO Viewer, Çek ISDS sistemindeki mesajları ve tebliğ alındılarını yerel bir Win32 arayüzünde okur.

## DOSYALAR VE SEKMELER

Dosya > Aç (Ctrl+O) veya «Klasör aç» komutunu seçin, ZFO dosyalarını pencereye veya uygulama simgesine bırakın
veya dosya adlarını komut satırına iletin. Her mesajın kendi sekmesi vardır. Ctrl+Tab ve Ctrl+Shift+Tab
sekmeleri değiştirir. Ctrl+W veya orta tıklama bir sekmeyi kapatır. Dosya > Tümünü kapat her sekmeyi kapatır.
Dosya menüsü son sekiz dosyayı hatırlar. Dosya > Bir Kopyayı Farklı Kaydet, orijinal ZFO'yu, zarfı ve ekleri
dahil olmak üzere değişmeden kaydeder ve geçerli sekmeyi orijinal dosyada açık tutar. Alt+F4 uygulamadan
çıkar.

## MESAJLARI OKUYUN

Mesaj görünümü, boş alanlar ve uzantılar da dahil olmak üzere mevcut tüm meta verileri görüntüler. İlgili
uygulamada açmak için bir ekin adını tıklayın veya bir kopyasını kaydetmek için yanındaki Kaydet'i tıklayın.
İlgili içerik menüsüne ilişkin metni, bir sekmeyi veya durum çubuğunu sağ tıklayın.

Seçenekler > Yakınlaştır (Ctrl++), Uzaklaştır (Ctrl+-) ve Gerçek Boyut (%100) (Ctrl+0), mesajların ve XML
kaynağının yakınlaştırmasını değiştirir. Kısayollar hem ana klavyeyi hem de sayısal tuş takımını destekler.
Her sekme kendi yakınlaştırmasını korur.

## XML KAYNAĞI VE DIŞA AKTARMA

“Renkli vurgulama” geçerli görünümün renklerini açar veya kapatır. Mesaj ve XML ayarları birbirinden
bağımsızdır. Seçenekler > XML Kaynağını Görüntüle (Ctrl+U), biçimlendirilmiş XML'i yeni bir sekmede açar. Bu
komut kaynak sekmesinde devre dışıdır. Komutun tekrarlanması mevcut kaynak sekmesini seçer. Dosya > Dışa aktar
(Ctrl+E), BOM ile ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict,
XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT ve DOCX, Office gerektirmez. XML dışa aktarma, kaynak
görünümle aynı girintiyi kullanır.

## BUL

“Bul” (Ctrl+F), etkin mesaj, XML, yardım veya lisans metninde arar. F3 sonraki, Shift+F3 önceki eşleşmeyi
bulur. Seçenekler harf duyarlılığını, yönü, tam sözcükleri ve satır sınırlarını belirler. Düzenli ifadeler çok
satırlı eşleştirmeyle ECMAScript kullanır; bu modda ayrı sözcük ve satır sınırı seçenekleri kapalıdır.
Geçmişten seçim, arama seçeneklerini de geri yükler.

## YAZDIR

“Sayfa Yapısı” kenar boşluklarını ve yazdırma ayarlarını belirler. “Yazdır” (Ctrl+P) etkin mesajı, XML’yi,
yardımı veya lisans metnini yazdırır.

## TERCİHLER

“Tercihler” (Ctrl+G), arayüz ve yardım için 36 dil sunar. İlk açılış Windows görüntüleme dilini,
desteklenmiyorsa ABD İngilizcesini kullanır; elle seçilen dil kaydedilir. Mesaj ve XML yazı tipleri ayrı
seçilir. Varsayılan düğmeleri, arayüzü, yardımı veya lisansı değiştirmeden sistem mesaj yazı tipini ve XML
için Consolas 9 puntoyu geri yükler. İki renkli vurgulama da başlangıçta açıktır; mesajlarda yalnızca bölüm
başlıkları renklendirilir. Varsayılan ad uzunlukları sekmelerde 80, başlıkta 40 karakterdir; 8–255 aralığı
geçerlidir. Çift tıklayarak kapatma, birden çok örnek ve yumuşak kaydırma başlangıçta kapalıdır. “Son açılan
dosyaları hatırla” seçeneği de kapalıdır. Açıldığında, dosya bağımsız değişkeni olmadan sonraki başlatmada
çıkışta açık olan mesajlar geri yüklenir; eksik dosyalar atlanır. Son dosyalar listesi bu seçenekten
bağımsızdır. «Temizle» düğmesi listeyi hemen temizler. Tamam ve “Uygula” değişiklikleri kaydeder; “İptal” son
uygulamadan sonraki değişiklikleri iptal eder.

## ARAÇLAR

“Araçlar” > “Dosyaları yeniden adlandır ve yinelenenleri kaldır” aracı açar. Bir klasör seçin; ad parçalarını
oklarla veya çift tıklayarak sağ listeye taşıyın, yukarı ve aşağı oklarla sıralayın. Parçalar: Tebliğ tarihi
(YYYYMMDD); Tebliğ tarihi (YYYY-MM-DD); Tebliğ saati (HHMM); Tebliğ saati (HH.MM); Mesaj Kimliği; Alındı /
gönderildi (A/G); Veri kutumun kimliği; Konu (ASCII). Başlangıç seçimi: Tebliğ tarihi (YYYY-MM-DD); Mesaj
Kimliği; Alındı / gönderildi; Konu (ASCII); saat seçili değildir. Ayırıcılar: Boşluk; Kısa çizgi; Alt çizgi.
Önizleme adı gösterir.

Veriler eski dosya adından değil XML’den alınır. Kendi veri kutunuz alınan mesajlarda alıcının,
gönderilenlerde gönderenin kutusudur. Tarih ve saat kutuya varıştan değil, CET/CEST’ye çevrilen
dmAcceptanceTime alanından alınır. Gerekli veri yoksa dosya yeniden adlandırılmaz. Önce konu ASCII’ye
çevrilir; sonra yalnızca konu, üç nokta eklenmeden kısaltılır. Böylece ayırıcı, numara ve uzantı dahil tam ad,
sekme adı uzunluk sınırına sığar. Ad çakışmalarında [1], [2] vb. eklenir.

“Dönüştür”, alt klasörlerdeki ZFO dosyalarını da işler ve bulundukları yerde aşamalı olarak yeniden
adlandırır. Durum çubuğu geçerli yolu, ardından sonucu gösterir. İşlem sırasında ayarlar ve kapatma
engellenir; form daha sonra açık kalır. Seçim, sıra ve ayırıcı kaydedilir. Klasör yalnızca metni değişmişse ve
mevcutsa kaydedilir.

Yinelenenlerin kimliği, yönü ve ekler dahil tüm içeriği aynı olmalıdır. Eskiler kalıcı olarak silinir; CMS
zarfında en yeni imza veya arşiv zaman damgası olan kopya kalır. Silmeden önce dosyalar kilitlenerek tüm
içerik yeniden karşılaştırılır. Araç imzaları doğrulamaz ve ekleri çözmez. Okunamayan zaman damgaları otomatik
silmeyi engeller. Kaybolan, değişen veya kilitlenemeyen dosyalar atlanır; kalanlar işlendiğinde uyarı
gösterilir.

## İMZALAR

Program, CMS zarfının ve zaman damgası belirteçlerinin kriptografik imzalarını çevrimdışı doğrular. Yeniden
adlandırma aracı içerikleri karşılaştırır ve zaman damgalarını okur; imzaları doğrulamaz. Sertifika güveni,
iptal durumu, zaman damgasının mesajla bağlantısı ve imzanın uzun vadeli geçerliliği denetlenmez.

## Derleme

ZfoViewer.slnx'i Visual Studio 2026'da açın veya bir Geliştirici Komut İstemi kullanın:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Proje, Release yapılandırmasında v145, Windows SDK 10.0, Unicode Win32, C++20 ve statik olarak bağlantılı bir
C++ çalışma zamanı kullanarak Windows Vista ve sonraki sürümlerini hedefliyor. Derleyici uyarıları her iki
yapılandırmada da seviye 4'ü (`/W4`) kullanır. Windows XP desteklenmiyor. Derleme çıktıları seçilen
konfigürasyon adı altında çözüm köküne gider.

Kaynak hazırlama adımı, sağlanan WebP DLL dosyasını paketler. PackageRelease.ps1, mevcut imzalama ve paketleme
iş akışını temel alır ve önceden oluşturulmuş bir Release yürütülebilir dosyası üzerinde çalışır. Paketleme ve
imzalama ayrı kullanıcı eylemleridir; normal bir derleme ZIP oluşturmaz.

Uygulama MIT lisanslıdır. Birlikte verilen libwebp kendi lisansını kullanır; bkz.
[license.txt](../license.txt).
