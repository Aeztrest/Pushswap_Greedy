# push_swap — Öğrenme ve Sunum Rehberi

Bu dosya teslim edilecek projenin parçası değil, çalışma notudur. Repoya gönderme.

Okuma sırası: 1 → 2 → 3 (genel resim), sonra 4–9 (dosya dosya kod), 10 (sistem tarafı), 11–12 (sunum hazırlığı).

---

## 1. Proje ne yapıyor?

Elinde iki yığın (stack) var: `a` ve `b`. Program başlarken sayılar `a`'da, `b` boş. İlk argüman `a`'nın **tepesi**.

Amaç: `a`'yı küçükten büyüğe sıralamak (en küçük tepede), ama sayılara doğrudan dokunamazsın. Sadece şu 11 hamle var:

| hamle | ne yapar |
|---|---|
| `sa` / `sb` | a'nın (b'nin) tepedeki iki elemanını yer değiştirir |
| `ss` | `sa` ve `sb` aynı anda |
| `pa` | b'nin tepesini alır, a'nın tepesine koyar |
| `pb` | a'nın tepesini alır, b'nin tepesine koyar |
| `ra` / `rb` | yığını yukarı döndürür: tepedeki eleman en alta gider |
| `rr` | `ra` ve `rb` aynı anda |
| `rra` / `rrb` | ters döndürür: en alttaki eleman tepeye gelir |
| `rrr` | `rra` ve `rrb` aynı anda |

**Program sıralama yapmıyor, sıralamanın tarifini yazıyor.** Çıktısı, her satırda bir hamle olan bir listedir. Bu listeyi `checker_linux` okur, hamleleri kendi yığınlarında uygular, sonunda `a` sıralı ve `b` boşsa `OK` basar.

```sh
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG    # OK
```

Not edilen şey **hamle sayısı**. Subject'in eşikleri: 100 sayı için 700'ün altı, 500 sayı için 5500'ün altı "excellent". Bu yüzden projedeki "karmaşıklık" (O(n²) vb.) işlemcinin harcadığı zamanı değil, **basılan hamle sayısını** ölçer. Sunumda bu ayrımı mutlaka söyle.

### Bu sürümün ekstraları

Dört strateji var, bayrakla seçiliyor:

| bayrak | strateji | hamle sayısı sınıfı |
|---|---|---|
| `--simple` | insertion sort uyarlaması | O(n²) |
| `--medium` | parçalı (chunk) açgözlü yerleştirme | O(n·√n) |
| `--complex` | açgözlü yerleştirme + radix sort güvencesi | O(n log n) |
| `--adaptive` | girdinin "düzensizliğine" bakıp üçünden birini seçer (varsayılan) | — |

`--bench` bayrağı da stderr'e istatistik basar (düzensizlik, kullanılan strateji, toplam hamle, hamle başına sayı).

---

## 1.5 Algoritmamız ne? (tek sayfalık cevap)

"Hangi algoritmayı kullandınız?" sorusunun cevabı:

> **Maliyet tabanlı açgözlü yerleştirme (cost-based greedy insertion).** 42 öğrencileri arasında "Turk algoritması" diye bilinen yöntemin bir çeşidi. Bunu üç farklı ayarla çalıştırıyoruz ve girdinin düzensizliğine göre hangisinin kullanılacağını program kendisi seçiyor.

Ana fikir üç adımdır:

1. **a → b:** a'da 3 eleman kalana kadar, her adımda a'daki adayların hepsi için "bunu b'deki doğru yerine koymak kaç hamle tutar?" hesaplanır ve **en ucuz olan** taşınır. b bu sırada hep sıralı (dairesel, büyük tepede) kalır.
2. **3'lü sıralama:** a'da kalan 3 eleman en fazla 2 hamleyle sıralanır.
3. **b → a:** b'deki her eleman a'da kendisinden büyük en küçük elemanın (ardılının) üstüne konur. En sonda a döndürülüp en küçük tepeye getirilir.

Hamleyi ucuzlatan iki numara:
- Tepeye getirirken hep kısa yön seçilir (`ra` mı `rra` mı) → `rot_cost`.
- a ve b aynı yöne dönecekse ikisi tek hamlede döndürülür (`rr` / `rrr`) → `move_cost`, `rotate_both`.

### Dört stratejinin her biri hangi algoritma?

| strateji | algoritma | klasik karşılığı |
|---|---|---|
| simple | a'nın tepesindekini sırayla al, b'deki yerine yerleştir. Aday seçimi yok. | insertion sort |
| medium | Açgözlü yerleştirme, ama adaylar yalnızca sıradaki 3 rank parçasından (chunk) seçilir. | chunk'lı insertion sort |
| complex | Açgözlü yerleştirme, bütün elemanlar aday. Hamle sayısı `2n·⌈log₂ n⌉` sınırını aşarsa onun yerine radix sort basılır. | Turk algoritması + LSD radix sort güvencesi |
| adaptive | Düzensizliği ölçer: < 0.2 simple, < 0.5 medium, diğer durumda complex. | — |

Yani kodda **üç klasik algoritma** var: insertion sort, açgözlü (greedy) yerleştirme ve radix sort. Medium ile complex aynı fonksiyonu (`sort_greedy`) paylaşır; aralarındaki tek fark `chunks` parametresidir.

Hepsinin ortak ön hazırlığı: değerler **rank**'e çevrilir (en küçük 0, en büyük n-1) ve algoritmalar bu rank'ler üzerinde çalışır.

Ayrıntılar bölüm 8 ve 9'da.

---

## 2. Dosya haritası

| dosya | görevi |
|---|---|
| `push_swap.h` | tüm tipler (enum, struct) ve fonksiyon prototipleri |
| `main.c` | program akışı, düzensizlik hesabı, strateji seçimi |
| `parse.c` | bayrakları okur, argümanları dolaşır, hata durumunu yönetir |
| `parse_utils.c` | metni tam sayıya çevirir (katı kontrol), kelime sayar, tekrar arar |
| `stack.c` | iki yığını oluşturur, değerleri **rank**'e çevirir, sıfırlar, serbest bırakır |
| `ops.c` | 11 hamlenin kendisi + `do_op` (uygula, say, yazdır) |
| `moves.c` | döndürme maliyeti, yerleştirme pozisyonu, döndürme yardımcıları |
| `sort_utils.c` | `is_sorted`, min/max indeksi, 3 elemanı sıralama, chunk sayısı |
| `sort_simple.c` | simple strateji |
| `sort_greedy.c` | medium ve complex'in ortak motoru |
| `sort_complex.c` | radix sort ve complex strateji |
| `bench.c` | hamle isimleri ve `--bench` çıktısı |
| `utils.c` | `ft_strlen`, `ft_strcmp`, `write` tabanlı yazdırma |
| `Makefile` | derleme kuralları |
| `checker_linux` | 42'nin verdiği doğrulayıcı (bizim kodumuz değil) |
| `tester.sh`, `speed_test.sh` | test betikleri (teslim kodunun parçası değil) |

Neden bu kadar çok küçük dosya? 42 Norm'u: fonksiyon en fazla 25 satır, dosya başına en fazla 5 fonksiyon, `for` yasak (hep `while`), global değişken yok. Kodun şekli büyük ölçüde bu kurallardan geliyor.

---

## 3. Program akışı (kuş bakışı)

`main.c` içindeki `main`:

```
parse_input()        argv -> in.nums (int dizisi), in.n, bayraklar
   hata varsa        "Error\n" stderr'e, çıkış kodu 1
in.n == 0            hiçbir şey basma, çıkış kodu 0
compute_disorder()   girdinin düzensizliği, 0.0 – 1.0
pick_strategy()      bayrak verildiyse o; yoksa düzensizliğe göre
init_ps()            üç dizi için malloc, değerler -> rank, a'yı doldur
run_strategy()       sort_simple / sort_greedy / sort_complex
                     (bunlar do_op çağırır, do_op hamleyi stdout'a yazar)
print_bench()        sadece --bench varsa, stderr'e
free_ps(), free()    belleği geri ver
```

### Düzensizlik (`compute_disorder`)

Bütün `(i < j)` çiftlerine bakar; `nums[i] > nums[j]` olan çiftleri (tersine çevrilmiş çiftler, "inversion") sayar ve toplam çift sayısına böler.

- Sıralı girdi → 0.0
- Tam ters sıralı → 1.0
- Rastgele → 0.5 civarı

Örnek `4 67 3 87 23`: 10 çift var, yanlış sıradakiler (4,3), (67,3), (67,23), (87,23) → 4/10 = %40.

### Strateji seçimi (`pick_strategy`)

| düzensizlik | seçilen |
|---|---|
| < 0.2 | simple |
| 0.2 – 0.5 | medium |
| ≥ 0.5 | complex |

Mantık: simple'ın maliyeti yaklaşık `2n + 2·(inversion sayısı)`. Düzensizlik azsa inversion az, simple ucuz. Düzensizlik arttıkça simple'ın maliyeti doğrusal büyür, o yüzden bırakılır.

---

## 4. Veri yapıları (`push_swap.h`)

```c
typedef struct s_stack { int *v; int len; } t_stack;
```
Yığın bir `int` dizisi. **`v[0]` tepe**, `v[len-1]` dip. Bağlı liste yok.

```c
typedef struct s_ps {
    t_stack a, b;
    int *ranks;          // girdinin rank'leri, sıfırlamak için saklanır
    int n;
    int silent;          // 1 ise hamleler yazdırılmaz, sadece sayılır
    int total;           // toplam hamle
    int count[OP_COUNT]; // hamle başına sayaç
} t_ps;
```
Programın bütün durumu bu tek struct. Her fonksiyona `t_ps *ps` işaretçisiyle gider: struct kopyalanmaz, herkes aynı belleği değiştirir.

```c
typedef enum e_op { OP_SA, OP_SB, ... OP_RRR } t_op;   // 0..10
```
Enum değerleri 0'dan başlayan tam sayılar. Bu sayede `count[op]++` ile sayaç dizisine, `names[op]` ile isim dizisine doğrudan indeks olarak kullanılıyor.

```c
typedef struct s_move { int idx, cost_a, cost_b, cost; } t_move;
```
Açgözlü algoritmada "a'daki `idx` elemanını b'ye taşımak kaça patlar" bilgisini taşır.

`t_input`: parse sonucu (`nums`, `n`, `bench`, `has_strategy`, `strategy`).

Başlıktaki `#ifndef PUSH_SWAP_H … #endif` (include guard): başlık aynı derleme biriminde iki kez dahil edilirse tiplerin iki kez tanımlanmasını engeller.

---

## 5. Girdi okuma (`parse.c`, `parse_utils.c`)

### Adımlar

1. `parse_input` yapıyı sıfırlar (varsayılan strateji `ADAPTIVE`).
2. `parse_flags`: `argv[1]`'den başlayıp bayrak olanları tüketir. İlk bayrak olmayan argümanda durur ve onun indeksini döner. Aynı tür bayrak iki kez gelirse (`--bench --bench` ya da `--simple --medium`) -1 → hata.
3. `count_all_tokens`: kalan argümanlardaki toplam sayı adedini bulur. Her argümanda boşlukla ayrılmış birden fazla sayı olabilir (`"3 2 1" 0`). İçinde hiç sayı olmayan argüman (`""` veya `" "`) hata.
4. `malloc(sizeof(int) * n)`: tam gereken kadar yer ayrılır. Önce saymanın sebebi bu: dizinin boyutunu `malloc`'tan önce bilmek gerekiyor.
5. `fill_tokens` → `parse_token`: her kelimeyi sayıya çevirir.
6. `has_duplicates`: aynı sayı iki kez varsa hata.

Herhangi bir hata: `free(in->nums)`, stderr'e `Error\n`, `main` 1 döner. (`free(NULL)` güvenlidir, o yüzden `nums` hiç ayrılmamışsa da sorun yok.)

### `parse_token` satır satır

- İsteğe bağlı tek bir `+` veya `-`.
- Ardından en az bir rakam olmalı (`-`, `+`, `abc` hata).
- Her rakamda `n = n * 10 + (c - '0')`. `c - '0'`: karakterler bellekte ASCII kodu olarak durur, `'0'` 48, `'7'` 55; fark rakamın değerini verir.
- `n` bir `long` (Linux x86-64'te 64 bit). Her rakamdan sonra `n * sign` değeri `INT_MAX` / `INT_MIN` ile karşılaştırılır; aşarsa hata. Sınır aşıldığı anda döngü durduğu için `long` hiç taşmaz. `int` ile yapılsaydı taşma olurdu ve C'de işaretli taşma tanımsız davranıştır.
- Sayıdan sonra boşluk ya da string sonu gelmeli (`12a` hata).

### Kabul / ret tablosu (hepsi denendi)

| girdi | sonuç |
|---|---|
| `./push_swap` | çıktı yok, kod 0 |
| `./push_swap --simple` | çıktı yok, kod 0 |
| `./push_swap 5` | çıktı yok (zaten sıralı) |
| `"3 2" "1"` | geçerli |
| `+5 -0` | geçerli |
| `""`, `" "` | Error |
| `1 a`, `-`, `+` | Error |
| `1 1`, `1 01` | Error (tekrar; `01` de 1'dir) |
| `2147483648`, `-2147483649` | Error (int dışı) |
| `1 --simple` | Error (bayrak sayılardan sonra gelemez) |
| `--simple --medium 1`, `--bench --bench 1` | Error |

Ayırıcı olarak yalnızca boşluk ve tab kabul edilir.

---

## 6. Yığınların kurulması ve rank (`stack.c`)

`init_ps` üç dizi ayırır (`ranks`, `a.v`, `b.v`), her biri `n` elemanlık. `b` de `n` elemanlık çünkü en kötü durumda bütün elemanlar b'ye geçer. Üçünden biri bile başarısız olursa hepsi serbest bırakılır.

### Rank nedir, neden var?

Her değer, "girdide kendisinden küçük kaç sayı var" bilgisiyle değiştirilir:

```
değerler: 4  67  3  87  23
rank:     1   3  0   4   2
```

Rank'leri sıralamak değerleri sıralamakla aynı şeydir (sıra ilişkisi korunur). Faydaları:

- Değerler 0..n-1 aralığına sıkışır, negatif sayı kalmaz. Radix sort bitlere baktığı için buna muhtaç (bkz. bölüm 10).
- Chunk sınırları basitleşir: "rank'i 0–24 olanlar" demek "en küçük 25 sayı" demek.
- Radix'in tur sayısı değerlerin büyüklüğüne değil, eleman sayısına bağlı olur.

`rank_of` her eleman için bütün diziyi tarar: işlemci açısından O(n²), 500 eleman için 250 bin karşılaştırma, ihmal edilir.

`reset_ps`: rank'leri yeniden `a`'ya kopyalar, `b`'yi boşaltır, sayaçları ve `silent`'ı sıfırlar. Complex strateji bunu "deneme turundan" sonra başa dönmek için kullanıyor.

---

## 7. Hamleler (`ops.c`)

Dizide `v[0]` tepe olduğu için:

- **swap**: `v[0]` ile `v[1]` yer değiştirir. 2'den az eleman varsa hiçbir şey yapmaz.
- **push(from, to)**: `to`'nun bütün elemanları bir sağa kaydırılır, `to->v[0] = from->v[0]`, sonra `from`'un elemanları bir sola kaydırılır. Kaydırma **sondan başa** yapılır (`i = to->len`'den aşağı), yoksa elemanlar birbirinin üzerine yazılır.
- **rotate(s, 0)** (`ra`): `v[0]` saklanır, herkes bir sola kayar, saklanan sona yazılır.
- **rotate(s, 1)** (`rra`): son eleman saklanır, herkes bir sağa kayar, saklanan başa yazılır.

`apply_op` içinde `else if` değil ayrı `if`'ler var; `OP_SS` hem a hem b için swap koşulunu sağlar, böylece `ss`, `rr`, `rrr` için ayrı kod yazılmamış.

### `do_op`: tek giriş kapısı

```c
apply_op(ps, op);      // yığını değiştir
ps->count[op]++;       // sayaç
ps->total++;
if (!ps->silent)       // yazdır
    "ra\n" -> stdout
```

Sıralama algoritmaları yığına **sadece** `do_op` üzerinden dokunur. Bu sayede: yazdırılan her hamle gerçekten uygulanmıştır, sayaçlar her zaman doğrudur, ve `silent = 1` yapınca aynı algoritma "sessiz prova" olarak çalıştırılabilir.

Her hamle dizinin tamamını kaydırdığı için işlemci açısından O(n). Bağlı listede O(1) olurdu, ama birkaç bin hamle × birkaç yüz eleman çok küçük bir iş; karşılığında tek ve basit bir veri yapısı var, eleman başına `malloc` yok.

---

## 8. Yardımcı hesaplar (`moves.c`, `sort_utils.c`)

Bu fonksiyonlar algoritmaların temeli; sunumda en çok bunlar sorulur.

### `rot_cost(idx, len)` — en kısa yoldan tepeye getir

`idx`'teki elemanı tepeye getirmek için iki yol var: `idx` kez yukarı döndür (`ra`) ya da `len - idx` kez ters döndür (`rra`). Kısa olanı seçer ve **işaretli** döner:

- pozitif → o kadar `ra`/`rb`
- negatif → o kadar `rra`/`rrb`

Örnek `len = 5`: idx 1 → +1, idx 4 → -1.

### `move_cost(cost_a, cost_b)` — iki yığını birlikte döndürmenin maliyeti

İkisi aynı yöndeyse ortak kısım `rr`/`rrr` ile tek hamlede yapılır: maliyet `max(|a|, |b|)`. Yönler zıtsa birleştirilemez: `|a| + |b|`.

### `rotate_both` / `rotate_one`

`rotate_both` önce ortak kısmı `rr`/`rrr` ile yapar, kalanı `rotate_one` ile tek tek tamamlar. `rotate_one` işaretli maliyeti alıp o kadar `ra`/`rra` (veya b için `rb`/`rrb`) basar.

### `insert_index(s, value, ascending)` — "bu eleman nereye girmeli?"

Yığın **dairesel sıralı** tutulur: tepe nerede olursa olsun, döndürünce sıralı hale gelir.

- `b` için (`ascending = 0`, büyük tepede): `value`'dan **küçük olanların en büyüğünü** bulur. `value` onun hemen üstüne gelmeli. Yani o eleman tepeye döndürülür, sonra `pb`.
- `a` için (`ascending = 1`, küçük tepede): `value`'dan **büyük olanların en küçüğünü** bulur (ardılı).
- Böyle bir eleman yoksa (`value` yeni en küçük ya da en büyük): b için en büyüğün, a için en küçüğün indeksi döner. Dairesel dizide yeni uç değer her zaman "dikiş yerine" girer.

### `sort_utils.c`

- `is_sorted`: komşu çiftlere bakar.
- `extreme_index(s, want_min)`: min ya da max'ın indeksi.
- `sort_three`: a'da 3 eleman varsa en büyüğü dibe yollar (tepedeyse `ra`, ortadaysa `rra`), sonra tepedeki ikisi tersse `sa`. En fazla 2 hamle. 2 eleman için sadece `sa` kontrolü çalışır.
- `chunk_count(n)`: tam sayı karekök (`root`) bulur, `root / 5` döner, en az 4. **Dikkat:** n = 100 için root 10 → 2 → 4; n = 500 için root 22 → 4 → 4. Yani 624 elemana kadar chunk sayısı hep 4'tür; formül ancak 625 ve üstünde devreye girer.

---

## 9. Algoritmalar

### 9.1 Simple (`sort_simple.c`) — O(n²)

```
a zaten sıralıysa çık
a boşalana kadar:
    a'nın tepesindeki elemanın b'deki yerini bul (insert_index)
    b'yi oraya döndür (kısa yoldan)
    pb
b'nin en büyüğünü tepeye döndür
hepsini pa ile geri at
```

b sürekli sıralı (büyük tepede) tutulur. Sonda b'den a'ya atarken en büyük önce gider, en dibe oturur; en küçük en son gider, tepede kalır.

Üst sınır: bir yerleştirme en fazla `|b| / 2` döndürme → toplamda yaklaşık n²/4.

Neden az düzensiz girdide iyi: art arda gelen sayılar birbirine yakınsa b'deki yerleştirme noktası neredeyse hiç kaymaz, döndürme gerekmez; maliyet 2n'ye (her eleman için bir `pb` + bir `pa`) yaklaşır.

Zayıf yanı: küçük girdilerde israf eder. `--simple 2 1` beş hamle basar (`pb pb rb pa pa`), oysa `sa` yeter.

### 9.2 Açgözlü motor (`sort_greedy.c`) — medium ve complex'in kalbi

Üç aşama:

**(1) `push_to_b`** — a'da 3 eleman kalana kadar:
- a'daki her aday için `eval_move`: `cost_a` (adayı a'nın tepesine getirme), `cost_b` (b'yi adayın gireceği yere döndürme), `cost = move_cost(cost_a, cost_b)`.
- `best_move`: en ucuz adayı seçer.
- `rotate_both` + `pb`.

"Açgözlü" (greedy) adı buradan: her adımda **o an en ucuz olan** hamle seçilir, ileriye bakılmaz.

**(2) `sort_three`** — a'da kalan 3 elemanı en fazla 2 hamleyle sıralar.

**(3) `push_back_to_a`** — b'nin tepesindeki her eleman için a'daki ardılını bulur (`insert_index(..., 1)`), a'yı oraya döndürür, `pa`. b zaten sıralı geldiği için bu aşamada döndürmeler çok kısadır. En sonda a, en küçük eleman tepeye gelecek şekilde döndürülür.

**Chunk penceresi (medium'u complex'ten ayıran tek şey):**

Rank'ler `chunks` adet eşit parçaya bölünür (`size = ceil(n / chunks)`). Adaylar yalnızca `[lo, lo + 3·size)` aralığındaki rank'lerdir: mevcut chunk ve sonraki iki chunk. Mevcut chunk'ın (`[lo, lo + size)`) a'da elemanı kalmadıysa `lo += size` ile pencere ilerler.

- `chunks = 1` (complex): `size = n`, herkes aday.
- medium: `chunk_count(n)` chunk. b'ye elemanlar kabaca küçükten büyüğe, parti parti gider. Bu, b'deki yerleştirme noktasının hep son gelen birkaç chunk içinde kalmasını sağlar; b'de uzun döndürme gerekmez. Sınıfı O(n·√n) yapan budur.

**Elle izleme: `4 67 3 87 23`** (düzensizlik %40 → medium; chunks = 4, size = 2)

```
rank:  a = [1 3 0 4 2]   b = []
pb     a = [3 0 4 2]     b = [1]        b boş, tepedeki eleman bedava
pb     a = [0 4 2]       b = [3 1]      3, 1'in üstüne girer, 1 zaten tepede: bedava
       a'da 3 kaldı -> sort_three
rra    a = [2 0 4]                      en büyük (4) ortadaydı, dibe gitti
sa     a = [0 2 4]
       geri dönüş: b tepesi 3, ardılı 4 (idx 2), rot_cost(2,3) = -1
rra    a = [4 0 2]
pa     a = [3 4 0 2]     b = [1]
       b tepesi 1, ardılı 2 (idx 3), rot_cost(3,4) = -1
rra    a = [2 3 4 0]
pa     a = [1 2 3 4 0]   b = []
       en küçük (0) idx 4'te, rot_cost(4,5) = -1
rra    a = [0 1 2 3 4]
```

Çıktı: `pb pb rra sa rra pa rra pa rra` — programın gerçek çıktısıyla aynı (9 hamle).

### 9.3 Radix sort (`sort_complex.c`)

LSD radix: en düşük anlamlı bitten başlayarak her bit için bir tur.

```
bir tur (bit k):
    a'daki her eleman için (tam a.len kez):
        rank'in k. biti 1 ise  ra   (a'nın dibine gider)
        0 ise                  pb   (b'ye gider)
    b'deki her şeyi pa ile geri at
```

Tur sonunda biti 0 olanlar üstte, 1 olanlar altta ve her grubun kendi iç sırası korunmuş olur (kararlı, "stable"). Bit 0, 1, 2… diye gidince son turda sayılar tam sıralanır.

- `(v >> bit) & 1`: sayıyı `bit` kadar sağa kaydır, en sağdaki bite bak.
- `bit_count(n)`: en büyük rank olan `n-1`'i yazmak için gereken bit sayısı. n = 100 → 7, n = 500 → 9.
- Her tur en fazla 2n hamle, tur sayısı ⌈log₂ n⌉ → toplam en fazla `2n·⌈log₂ n⌉`. 100 için 1400, 500 için 9000.

Radix'in hamle sayısı girdiden neredeyse bağımsızdır: garantisi sağlam ama pratikte açgözlüden pahalı. Rastgele girdide her turda elemanların yarısı `pb` + `pa` (2 hamle), yarısı `ra` (1 hamle) yer, yani tur başına yaklaşık 1,5n: 100 sayı için kabaca 1050, 500 için kabaca 6750 (hesapla bulunan tahmin; radix'i tek başına zorlayan bir bayrak olmadığı için ölçülmedi). Açgözlü aynı girdilerde ~560 ve ~5150 basıyor.

### 9.4 Complex strateji — "prova et, sonra karar ver"

```c
bound = 2 * n * bit_count(n);     // radix'in üst sınırı
ps->silent = 1;
sort_greedy(ps, 1);               // sessiz prova: sadece say
use_greedy = (ps->total <= bound);
reset_ps(ps);                     // başa dön (silent de 0 olur)
if (use_greedy) sort_greedy(ps, 1);   // bu sefer yazdırarak
else            sort_radix(ps);
```

Sebep: açgözlü pratikte en iyisi ama en kötü durumu için O(n log n) garantisi verilemiyor. Radix'in garantisi var. Çözüm ikisini birleştirmek: açgözlü sınırın altında kalırsa onu kullan, kalamazsa radix'e düş. Böylece çıktı **her durumda** `2n·⌈log₂ n⌉` hamleyi geçmez.

Rastgele girdilerde ve denediğim ters sıralı 100/500 girdilerinde hep açgözlü dalı basıldı; radix dalını tetikleyen bir girdi bulmadım. "Radix hiç çalışıyor mu?" diye sorulursa dürüst cevap: bir emniyet ağı, normal girdilerde devreye girmiyor.

Bedeli: açgözlü iki kez çalışır (bir sessiz, bir sesli), yani işlemci süresi iki katı. Hamle sayısı etkilenmez.

### 9.5 Ölçülen değerler

| strateji | 100 sayı (rastgele) | 500 sayı (rastgele) |
|---|---|---|
| simple | ~1500 | ~32000 |
| medium | ~590 | ~5400 |
| complex | ~560 | ~5150 |
| adaptive | ~575 | ~5300 |

(README'deki 20 denemelik ortalamalar.) Kendi ölçtüklerim:

- 3 eleman, bütün permütasyonlar: adaptive en fazla 2 hamle.
- 5 eleman, bütün permütasyonlar: adaptive en fazla 12 hamle (`1 2 3 5 4`; düzensizlik %10 olduğu için simple seçiliyor ve simple küçük girdide israf ediyor). medium/complex zorlanırsa en fazla 11.
- Tam ters sıralı 500 sayı: complex 1496 hamle.

Kendin ölçmek için: `./speed_test.sh` ya da `./push_swap --bench $ARG > /dev/null`.

---

## 10. Sistem tarafı: bu kod neden böyle yazıldı?

### 10.1 `argc` / `argv` nereden geliyor?

`./push_swap 3 "2 1"` yazdığında kabuk (zsh/bash) satırı boşluklardan böler, tırnak içini tek parça bırakır ve `execve` sistem çağrısıyla programı başlatır. Çekirdek, argüman stringlerini yeni sürecin stack belleğinin en tepesine kopyalar; `main`'e bunların adetini (`argc`) ve adres dizisini (`argv`) verir. `argv[0]` programın adıdır, o yüzden döngüler 1'den başlar.

Sonuçları:
- Her şey **metin** olarak gelir. `"42"` iki karakterdir (`'4'`, `'2'`), sayıya çevirmek bizim işimiz → `parse_token`.
- `ARG="3 2 1"; ./push_swap $ARG` üç argüman, `./push_swap "$ARG"` tek argüman verir. Program ikisini de desteklemek zorunda → `count_tokens` / `fill_tokens`.

### 10.2 Dosya tanımlayıcıları: stdout ve stderr

Her süreç üç açık "dosya" ile başlar: 0 = stdin, 1 = stdout, 2 = stderr. `write(fd, adres, uzunluk)` bunlara bayt yollar.

- Hamleler **fd 1**'e gider. `|` (pipe) yalnızca stdout'u bir sonraki programın stdin'ine bağlar; checker hamleleri buradan okur.
- `Error` ve `--bench` çıktısı **fd 2**'ye gider. Pipe'a girmedikleri için checker'ın okuduğu hamle listesini kirletmezler. `./push_swap --bench $ARG > /dev/null` komutunda hamleler çöpe gider, istatistik ekranda kalır; sebebi bu.

### 10.3 `write` bir sistem çağrısıdır

Program donanıma doğrudan erişemez. `write` çağrıldığında işlemci kullanıcı modundan çekirdek moduna geçer, çekirdek baytları terminale ya da pipe'ın tamponuna kopyalar, sonra geri döner. Bu geçiş normal bir fonksiyon çağrısından çok daha pahalıdır.

Bu projede `printf` yok, dolayısıyla tamponlama da yok: `do_op` her hamlede iki `write` yapar (isim + `\n`), `ft_putnbr_fd` her rakam için bir tane. 5000 hamle ≈ 10000 sistem çağrısı; milisaniyeler mertebesinde, sorun değil. "Nasıl hızlandırırdın?" sorusunun cevabı: hamleleri bir tampona biriktirip tek `write` ile basmak.

### 10.4 Bellek: stack ve heap

- `main`'deki `t_input in`, `t_ps ps`, bütün yerel değişkenler **stack**'te durur: fonksiyon çağrılınca yer açılır, dönünce kendiliğinden geri alınır. Boyutları derleme anında bellidir.
- Sayı adedi ancak çalışma anında belli olur, o yüzden diziler **heap**'ten `malloc` ile istenir. `malloc` gerekirse çekirdekten (`brk`/`mmap`) bellek alır ve bize bir adres döner; başarısız olursa `NULL` döner, bu yüzden her `malloc` kontrol ediliyor.
- Programda toplam 4 `malloc` var: `in.nums`, `ps.ranks`, `ps.a.v`, `ps.b.v`. Hepsi n elemanlık `int` dizisi; `sizeof(int)` 4 bayt, 500 sayı için toplam 8 KB. Sıralama boyunca hiç `malloc` yapılmaz.
- Süreç bitince çekirdek bütün belleği zaten geri alır, ama 42'de her `malloc`'un `free`'si istenir ve `valgrind` ile kontrol edilir. Kodda her çıkış yolunda (başarı, parse hatası, `init_ps` hatası) serbest bırakma var.
- Dizi bellekte **bitişik** durur. Kaydırma işlemleri art arda adreslere eriştiği için işlemci önbelleği (cache) açısından verimlidir; bağlı listede her düğüm ayrı bir `malloc`'tur ve bellekte dağınıktır.

### 10.5 Tam sayıların temsili

- `int` 32 bit, ikiye tümleyen (two's complement): aralık −2147483648 … 2147483647. Negatif tarafta bir fazla değer var; `parse_token`'daki kontrol işareti hesaba katarak (`n * sign`) yapıldığı için `-2147483648` doğru kabul edilir.
- Radix sort bitlere bakar. İkiye tümleyende negatif sayıların en üst biti 1'dir ve bit desenleri sıralarıyla uyuşmaz (−1 = 32 tane 1). Ham değerlerle radix yanlış sıralardı. Rank'ler 0..n-1 olduğu için sorun kalmıyor; ayrıca 9 bit yetiyor, 32 tur dönmek gerekmiyor.
- `>>` sağa kaydırma, `& 1` en düşük biti maskeleme. İşlemcide tek komutluk işlemler.

### 10.6 Çıkış kodu

`main`'in dönüş değeri sürecin çıkış kodudur; kabuk bunu `$?`'de tutar. 0 = başarı, 1 = hata. Betikler (`tester.sh`) programın başarısını buradan anlar.

### 10.7 Derleme ve Makefile

- Her `.c` dosyası ayrı derlenip `.o` (nesne dosyası) olur: `cc -c dosya.c -o dosya.o`. Sonra bağlayıcı (linker) bütün `.o`'ları birleştirip `push_swap` çalıştırılabilirini üretir.
- `push_swap.h` prototipleri taşır: `main.c` derlenirken `sort_simple`'ın gövdesi görülmez, yalnızca imzası bilinir; adresi bağlama aşamasında doldurulur.
- `%.o: %.c push_swap.h`: bir `.c` ya da başlık değişirse ilgili `.o` yeniden derlenir. `make` dosya tarihlerine bakar; hiçbir şey değişmediyse hiçbir şey yapmaz ("relink yok").
- `-Wall -Wextra -Werror`: bütün uyarılar açık ve uyarı = hata.
- **Süslü çıktı nasıl çalışıyor?** Komutların başındaki `@`, make'in komutu ekrana yazmasını engeller; onun yerine kendi `printf` satırlarımız görünür. `banner` kuralı kutuyu basar ve o an mevcut `.o` sayısını `.progress` dosyasına yazar. Her `.o` derlenirken sayaç bir artırılır, `sayaç * 24 / TOTAL` kadar dolu kare (`▓`) çizilir. `TOTAL := $(words $(OBJS))` dosya adedini verir (12). `[ -t 1 ]` çıktının terminal olup olmadığını sınar: terminalse renk kodları (`\033[32m` gibi ANSI kaçış dizileri) basılır, dosyaya ya da pipe'a yönlendirilmişse renksiz yazılır. Makefile içinde `$$` kabuğa tek `$` olarak gider (`$$n` → kabuk değişkeni `n`). Derleme bitince `.progress` silinir.
- Bu çıktı relink'e yol açmaz: ikinci `make`'te kutu ve "hazır" mesajı yine görünür ama hiçbir dosya derlenmez, bağlama yapılmaz.
- `clean` `.o`'ları, `fclean` ek olarak programı siler, `re` baştan derler. `.PHONY`: bu isimlerin dosya değil komut olduğunu belirtir.
- `static` fonksiyonlar (`swap`, `push`, `parse_token`, `eval_move`…): yalnızca kendi dosyalarından görünür. İsim çakışmasını önler ve "bu fonksiyon dosyanın iç işi" demektir.

### 10.8 Hamle karmaşıklığı ile işlemci karmaşıklığı ayrı şeyler

| | hamle sayısı | işlemci işi |
|---|---|---|
| radix | O(n log n) | hamle başına O(n) kaydırma |
| açgözlü, tek chunk | pratikte en az | her `pb` için bütün adaylar × `insert_index` taraması ≈ O(n²), toplam ≈ O(n³) |

500 eleman için O(n³) yaklaşık yüz milyon basit işlem, saniyenin altında. Proje hamle sayısıyla notlandığı için işlemci zamanı bilerek feda edilmiş.

---

## 11. Sunumdan önce düzeltmen / bilmen gerekenler

1. **README'de isim tutarsızlığı var.** İlk satır `ezakyure, nbay` diyor, "Contributions" bölümü `esadikog` ve `ezakyure`. Ayrıca o bölümde `(fill in: …)` yer tutucuları duruyor. Sunumdan önce doğru isimleri ve kimin ne yaptığını yaz.
2. README'de yapay zekâ kullanımı açıkça yazılı ("Claude Code ile daha büyük bir sürümden sadeleştirildi"). Değerlendirici bunu okuyacak ve kodu gerçekten anlayıp anlamadığını sınayacak. Bu rehberdeki elle izlemeyi (9.2) kâğıt üstünde kendin yapabilecek duruma gel.
3. Simple strateji küçük girdide israf ediyor (5 elemanda 12 hamleye kadar). Sorulursa: adaptive, düzensizlik < 0.2 olduğunda simple'ı subject'in eşiği gereği seçiyor; simple'ın tasarımı büyük ve az düzensiz girdiler için.
4. `chunk_count` 624 elemana kadar hep 4 döner (bölüm 8). "√n / 5" formülünü anlatırken bunu bil.
5. Radix dalı normal girdilerde çalışmıyor (bölüm 9.4).

---

## 12. Olası sorular ve kısa cevaplar

**Neden bağlı liste değil dizi?** Tek veri yapısı, eleman başına malloc yok, kod kısa. Hamle başına O(n) kaydırma var ama n birkaç yüz; önemsiz.

**Rank'e neden çeviriyorsunuz?** Sıra ilişkisi aynı kalır; negatifler ve büyük değerler gider; chunk sınırları ve radix için 0..n-1 aralığı gerekir.

**Düzensizlik nasıl hesaplanıyor?** Ters duran çiftlerin toplam çifte oranı. O(n²) karşılaştırma, hamle üretmeden önce bir kez.

**`rr` / `rrr` ne zaman kullanılıyor?** Açgözlüde a ve b aynı yöne döndürülecekse ortak kısım birleştirilir (`rotate_both`). Maliyet toplam yerine maksimum olur.

**Açgözlü neden a'da 3 eleman bırakıyor?** 3 eleman en fazla 2 hamleyle sıralanır; b'ye atıp geri almak (en az 2 hamle/eleman) daha pahalı. Geri dönüşte de a'da sıralı bir iskelet olması gerekir ki `insert_index` ardıl bulabilsin.

**b neden "büyük tepede" tutuluyor?** `pa` ile geri atarken büyükler önce gider ve a'da alta oturur; a küçük tepede olacak şekilde oluşur.

**`silent` ne işe yarıyor?** Complex strateji açgözlüyü önce yazdırmadan çalıştırıp hamle sayısını ölçüyor. Çıktı bir kez yazıldıktan sonra geri alınamayacağı için karar yazdırmadan önce verilmeli.

**Complex neden O(n log n)?** Çıktı ya açgözlünün sonucu (yalnızca `2n·⌈log₂ n⌉` sınırının altındaysa) ya da radix'in sonucu (zaten o sınırın altında). İki durumda da sınır aşılmaz.

**Medium neden O(n·√n)?** Yaklaşık √n chunk var. b'ye ekleme, pencere 3 chunk genişliğinde olduğu için eleman başına O(√n) döndürme; bir chunk'ı a'dan toplamak yaklaşık bir tur, O(n), chunk sayısı kadar tekrarlanır. İkisi de O(n·√n).

**Hata neden stderr'e?** stdout pipe ile checker'a gidiyor; hata mesajı hamle listesine karışmamalı.

**Bellek sızıntısı var mı, nasıl kontrol ettin?** `valgrind --leak-check=full ./push_swap …`. Dört malloc, her çıkış yolunda karşılığı free. (100 rastgele sayı, geçersiz girdi, tekrarlı girdi ve argümansız çalıştırmada valgrind temiz çıktı.)

**`2147483648` neden hata?** int'e sığmıyor. Dönüşüm `long` üzerinde yapılıp her rakamda sınır kontrol ediliyor.

**`op_name` içindeki dizi neden her çağrıda yeniden dolduruluyor?** Norm global değişkene izin vermiyor; yerel dizi her çağrıda kurulur. 11 atama, ihmal edilir.

**Hiç argüman verilmezse?** Hiçbir şey basmaz, 0 döner. Subject böyle istiyor.

---

## 13. Önerilen sunum akışı (10 dakika)

1. Problem: iki yığın, 11 hamle, çıktı bir hamle listesi (bölüm 1). Canlı: `./push_swap 2 1 3 6 5 8` ve checker.
2. Akış: parse → düzensizlik → strateji → sırala → yazdır (bölüm 3).
3. Veri yapısı: dizi, `v[0]` tepe, rank dönüşümü (bölüm 4, 6).
4. `do_op` ve tek giriş kapısı fikri (bölüm 7).
5. Açgözlü motor: `rot_cost`, `insert_index`, `move_cost`, tahtada 5 sayılık izleme (bölüm 8, 9.2).
6. Chunk penceresi ve radix güvencesi (bölüm 9.2–9.4).
7. Canlı ölçüm: `./speed_test.sh` ve `--bench` çıktısı.
8. Hata durumları: tablodan birkaç örnek (bölüm 5).
