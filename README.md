*This project has been created as part of the 42 curriculum by akacar.*

# Get Next Line

## Description
**Get Next Line**, bir dosya tanımlayıcısından (`fd` - file descriptor) her çağrıldığında tek bir satır okuyup döndüren bir C fonksiyonu (`char *get_next_line(int fd)`) yazmayı amaçlayan bir 42 projesidir. Döndürülen satır, dosya sonuna (EOF) ulaşılıp dosyanın `\n` ile bitmediği durumlar hariç, sonundaki `\n` (yeni satır) karakterini de içerir.

Bu proje sayesinde C dilinde dosya tanımlayıcılarının ve `read()` sistem çağrısının nasıl çalıştığını, bellek sızıntısı (memory leak) olmadan dinamik bellek yönetimini (`malloc` ve `free`) ve **statik değişkenler (`static variables`)** kullanarak fonksiyon çağrıları arasında veri saklamayı öğreniriz.

## Algorithm Explanation and Justification (Seçilen Algoritma ve Gerekçesi)
`read()` sistem çağrısı "satır" kavramını bilmez; her çağrıldığında dosyadan sabit olarak `BUFFER_SIZE` bayt kadar veri okur. Bu nedenle tek bir `read()` çağrısı:
- `BUFFER_SIZE` küçükse bir satırı tamamlamaya yetmeyebilir,
- `BUFFER_SIZE` büyükse mevcut satırı okuyup bir sonraki satırın karakterlerini de içine alabilir.

Her çağrıda mümkün olduğunca az okuma yapmak ve fazladan okunan karakterleri kaybetmemek için algoritmamız tek bir `static char *stash` değişkeni kullanır ve işi **3 modüler aşamaya** böler:

1. **Dosyadan Okuma ve Biriktirme (`ft_read_to_stash`):**
   - Geçici okuma tamponu (`buffer`) için `BUFFER_SIZE + 1` boyutunda heap belleği (`malloc`) ayrılır. (`BUFFER_SIZE = 10000000` gibi çok büyük değerlerde stack taşmasını / *Stack Overflow* hatasını önlemek için stack dizisi yerine `malloc` tercih edilmiştir.)
   - `ft_strchr_gnl` ile `stash` içinde `\n` karakteri olup olmadığı kontrol edilir. Yoksa, `\n` bulunana veya dosya sonuna (`read == 0`) gelinene kadar `read()` çağrılır ve okunan her parça `ft_strjoin_gnl` ile `stash` sonuna eklenir (eski `stash` içeride `free` edilir).
   - Eğer `read()` `-1` (okuma hatası) döndürürse hem `buffer` hem de `stash` derhal `free` edilir ve `NULL` döndürülür.

2. **Satırı Ayıklama (`ft_extract_line`):**
   - `stash` içindeki ilk `\n` veya `\0` karakterine kadar olan uzunluk hesaplanır, tam o boyutta yeni bir bellek (`line`) ayrılır ve satır (`\n` varsa dahil edilerek) buraya kopyalanır.

3. **Kalan Veriyi Güncelleme (`ft_update_stash`):**
   - `stash` içinde `\n` karakterinin konumu bulunur. Eğer `\n` yoksa (dosya sonuna gelindiyse) veya `\n` sonrasında başka karakter kalmadıysa, `stash` tamamen `free` edilir ve `NULL` döndürülür.
   - Eğer `\n` sonrasında bir sonraki satıra ait karakterler varsa, sadece bu artan karakterler için `new_stash` ayrılır, karakterler kopyalanır, eski `stash` `free` edilir ve `new_stash` döndürülür. Böylece bir sonraki `get_next_line()` çağrısı kaldığı yerden devam eder.

## Instructions

### Derleme (Compilation)
Kaynak dosyaları kendi test `main.c` dosyanızla birlikte `-D BUFFER_SIZE=n` bayrağını kullanarak derleyebilirsiniz:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

`-D BUFFER_SIZE` bayrağı verilmeden derlendiğinde `get_next_line.h` içinde tanımlı olan varsayılan değer (`42`) kullanılır:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Çalıştırma (Execution)
```bash
./gnl
```

## Resources
- Linux Manual Pages: `man 2 read`, `man 3 malloc`, `man 3 free`
- C `static` değişkenler ve bellek yönetimi dokümantasyonu (cppreference)
- **Yapay Zeka (AI) Kullanımı:** AI, proje subject kurallarının analizi, `static` değişken ve bellek yönetimi (memory leak / edge-case) mantığının anlaşılması ve Norminette kurallarının kontrolü aşamalarında çalışma rehberi olarak kullanılmıştır.
