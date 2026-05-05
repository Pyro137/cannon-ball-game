# Top Silahı 3D

Raylib ile yazılmış, C dilinde bir 3D top atma oyunu. Masanın üzerindeki nesneleri devirmek için top kullanırsın. Her bölümde farklı bir yapı var.

---

## İçindekiler

1. [Derleme ve Çalıştırma](#derleme-ve-çalıştırma)
2. [Nasıl Oynanır](#nasıl-oynanır)
3. [Dosya Yapısı](#dosya-yapısı)
4. [Bölüm Nasıl Değiştirilir / Yeni Bölüm Nasıl Eklenir](#bölüm-nasıl-değiştirilir--yeni-bölüm-nasıl-eklenir)
5. [Malzeme Nasıl Eklenir](#malzeme-nasıl-eklenir)
6. [Şekil Nasıl Eklenir](#şekil-nasıl-eklenir)
7. [Sabit Değerler (Hız, Yerçekimi vs.)](#sabit-değerler)
8. [Fizik Mantığı](#fizik-mantığı)

---

## Derleme ve Çalıştırma

### Gereksinimler

- [MinGW-w64](https://www.mingw-w64.org/) (gcc)
- [Raylib 5.5 (Win64 MinGW)](https://github.com/raysan5/raylib/releases)

Raylib'in şu yola kurulu olduğu varsayılıyor:

```
C:\raylib\prebuilt\raylib-5.5_win64_mingw-w64\
```

Farklı bir yol kullanıyorsan `build.bat` içindeki `-I` ve `-L` parametrelerini güncelle.

### Derleme

```bat
build.bat
```

Bu komut projeyi derler ve `oyun.exe` dosyasını üretir, ardından oyunu başlatır.

---

## Nasıl Oynanır

| Kontrol | Eylem |
|---|---|
| **Fare hareketi** | Nişan al |
| **Sol tık** | Mermi at |
| **SPACE** (kazanınca) | Sonraki bölüm |
| **R** | Bölümü yeniden başlat |

**Amaç:** Masanın üzerindeki tüm nesneleri yere düşür. Tüm nesneler devrilirse bölümü geçersin. Mermin biterse kaybedersin.

---

## Dosya Yapısı

```
cannon-ball-game/
│
├── main.c          → Oyun döngüsü, kamera, fare → açı hesabı
├── game.h          → Ana Game yapısı ve genel tanımlamalar
├── game.c          → Oyun başlatma (GameInit) ve güncelleme (GameUpdate)
│
├── physics.h/.c    → Fizik motoru: ateş, hareket, çarpışma
├── render.c        → Çizim: zemin, masa, nesneler, top, HUD
│
├── level.h/.c      → Bölüm tanımları (hangi nesne nerede)
├── object.h/.c     → Object yapısı ve MakeObject fonksiyonu
├── material.h/.c   → Malzeme renkleri, kütle, sürtünme, sekme
├── bullet.h        → Bullet yapısı
├── constants.h     → Oyun genelinde kullanılan sabit sayılar
│
└── build.bat       → Derleme komutu
```

### Hangi dosya ne işe yarar?

| Değiştirmek istediğin şey | Bakılacak dosya |
|---|---|
| Bölümdeki nesneler / düzen | `level.c` |
| Yeni bölüm eklemek | `level.c` + `constants.h` |
| Malzeme rengi / kütlesi / fizik değerleri | `material.c` |
| Yeni malzeme eklemek | `material.h`, `material.c`, `object.h` |
| Yeni şekil eklemek | `object.h`, `render.c` |
| Yerçekimi, mermi hızı, ekran boyutu | `constants.h` |
| Kamera açısı, namlu konumu | `main.c` |
| Nesnelerin nasıl çizildiği | `render.c` |
| Çarpışma / sekme mantığı | `physics.c` |

---

## Bölüm Nasıl Değiştirilir / Yeni Bölüm Nasıl Eklenir

Bölümler `level.c` dosyasında, `LoadLevel` fonksiyonu içinde `switch` bloklarıyla tanımlanır.

### Mevcut bir bölümü değiştirmek

Örnek — Bölüm 1'e (index `0`) yeni bir nesne eklemek:

```c
case 0:
    g->bullets_left = 5; // mermi sayısını değiştir

    // MakeObject(x, y, z, boyut, malzeme, şekil)
    g->objects[g->obj_count++] = MakeObject(0.0f, L1, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
    //                                       ^     ^    ^      ^     ^           ^
    //                                       x konumu  z konumu  boyut   malzeme   şekil
    //                                             ^
    //                                             y (yükseklik) — L1/L2/L3/L4 kullan
    break;
```

### Yükseklik katmanları

`level.c`'de masa yüzeyinden itibaren 4 katman tanımlıdır:

```c
float T  = TABLE_TOP_Y; // masanın hemen üstü (~1.1)
float L1 = T + 0.4f;   // 1. kat
float L2 = T + 1.2f;   // 2. kat
float L3 = T + 2.0f;   // 3. kat
float L4 = T + 2.8f;   // 4. kat
```

### Yeni bölüm eklemek

**1. Adım:** `constants.h` dosyasında bölüm sayısını artır:

```c
// constants.h
#define TOTAL_LEVELS  6   // 5'ti, 6 yaptık
```

**2. Adım:** `level.c` dosyasına yeni bir `case` ekle:

```c
case 5:  // 6. bölüm (index 5'ten başlar)
    g->bullets_left = 4;

    // Nesneleri yerleştir
    g->objects[g->obj_count++] = MakeObject(-1.0f, L1, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
    g->objects[g->obj_count++] = MakeObject( 0.0f, L2, -5.5f, 0.8f, MAT_STONE, SHAPE_SPHERE);
    g->objects[g->obj_count++] = MakeObject( 1.0f, L1, -5.5f, 0.8f, MAT_GLASS, SHAPE_CONE);
    break;
```

> **Not:** `MAX_OBJECTS` sabiti (şu an 32) aynı anda sahnede olabilecek maksimum nesne sayısını belirler. Çok kalabalık bölümler için `constants.h`'ta bu sayıyı artır.

### Nesne konumlandırma referansı

Masa, Z ekseni boyunca `-4.0` ile `-7.6` arasında, X ekseni boyunca `-4.5` ile `+4.5` arasındadır. Nesneleri bu aralıkta yerleştirirsen masanın üstüne oturur.

```
X ekseni:  -4.5 (sol kenar) ←→ +4.5 (sağ kenar)
Z ekseni:  -4.0 (öne yakın) ←→ -7.6 (arkaya yakın)
```

---

## Malzeme Nasıl Eklenir

Malzemeler `material.h` ve `material.c` dosyalarında tanımlanır.

### Adım 1 — `material.h`: enum'a yeni tür ekle

```c
typedef enum {
    MAT_WOOD,
    MAT_STONE,
    MAT_GLASS,
    MAT_METAL   // ← yeni malzeme
} MatType;
```

### Adım 2 — `material.c`: her fonksiyona yeni `case` ekle

```c
Color MatColor(MatType m) {
    switch (m) {
        case MAT_WOOD:  return (Color){139, 90,  43,  255};
        case MAT_STONE: return (Color){130, 130, 130, 255};
        case MAT_GLASS: return (Color){180, 220, 240, 140};
        case MAT_METAL: return (Color){180, 180, 200, 255}; // ← gümüş rengi
        default:        return WHITE;
    }
}

Color MatOutline(MatType m) {
    switch (m) {
        // ... diğerleri ...
        case MAT_METAL: return (Color){100, 100, 120, 255};
        default:        return BLACK;
    }
}

float MatMass(MatType m) {
    switch (m) {
        // ... diğerleri ...
        case MAT_METAL: return 6.0f; // ← taştan da ağır
        default:        return 2.0f;
    }
}

float MatRestitution(MatType m) {
    switch (m) {
        // ... diğerleri ...
        case MAT_METAL: return 0.55f; // ← çok seker
        default:        return 0.30f;
    }
}

float MatFriction(MatType m) {
    switch (m) {
        // ... diğerleri ...
        case MAT_METAL: return 0.25f; // ← az sürtünme, kayar
        default:        return 0.45f;
    }
}
```

### Adım 3 — Bölümde kullan

```c
// level.c içinde
g->objects[g->obj_count++] = MakeObject(0.0f, L1, -5.5f, 0.8f, MAT_METAL, SHAPE_BOX);
```

> **İpucu:** Eğer yeni malzemenin özel bir davranışı olmasını istiyorsan (örneğin cam gibi kırılsın) `physics.c` içinde `MAT_GLASS` kontrolü yapılan yerlere benzer kontroller ekle.

---

## Şekil Nasıl Eklenir

Şekiller `object.h` ve `render.c` dosyalarında tanımlanır.

### Adım 1 — `object.h`: enum'a yeni şekil ekle

```c
typedef enum {
    SHAPE_BOX,
    SHAPE_SPHERE,
    SHAPE_CONE,
    SHAPE_CYLINDER  // ← yeni şekil
} Shape;
```

### Adım 2 — `render.c`: `DrawObjects` fonksiyonuna çizim kodu ekle

```c
switch (g->objects[i].shape) {
    case SHAPE_BOX:
        DrawCube(p, s, s, s, fill);
        DrawCubeWires(p, s, s, s, outl);
        break;
    case SHAPE_SPHERE:
        DrawSphere(p, s * 0.5f, fill);
        DrawSphereWires(p, s * 0.5f, 8, 8, outl);
        break;
    case SHAPE_CONE:
        DrawCylinder((Vector3){p.x, p.y - s*0.4f, p.z}, 0.0f, s*0.5f, s, 8, fill);
        DrawCylinderWires((Vector3){p.x, p.y - s*0.4f, p.z}, 0.0f, s*0.5f, s, 8, outl);
        break;
    case SHAPE_CYLINDER:  // ← yeni
        DrawCylinder(p, s*0.4f, s*0.4f, s, 12, fill);
        DrawCylinderWires(p, s*0.4f, s*0.4f, s, 12, outl);
        break;
}
```

---

## Sabit Değerler

`constants.h` dosyasında oyunun temel parametreleri bulunur. Buradan kolayca değiştirilebilir:

```c
#define SCREEN_W      1200   // Pencere genişliği (piksel)
#define SCREEN_H      700    // Pencere yüksekliği (piksel)
#define MAX_BULLETS   10     // Aynı anda havada olabilecek max mermi
#define BULLET_SPEED  25.0f  // Merminin fırlatma hızı — artırırsan daha hızlı gider
#define GRAVITY       9.8f   // Yerçekimi — artırırsan nesneler daha çabuk düşer
#define MAX_OBJECTS   32     // Bir bölümde olabilecek max nesne sayısı
#define TABLE_Y       1.0f   // Masanın yüksekliği
#define TOTAL_LEVELS  5      // Toplam bölüm sayısı
```

### Sık kullanılan ayarlamalar

| İstenen değişiklik | Değiştirilecek sabit |
|---|---|
| Mermi daha hızlı gitsin | `BULLET_SPEED` artır |
| Nesneler daha çabuk düşsün | `GRAVITY` artır |
| Bölüme daha çok nesne sığsın | `MAX_OBJECTS` artır |
| Yeni bölüm eklendi | `TOTAL_LEVELS` artır |

---

## Fizik Mantığı

Fizik kodu `physics.c` dosyasındadır. Kabaca ne olduğunu anlamak için:

### Mermi Ateşleme (`FireBullet`)

Sol tık basılınca `bullets` dizisinde boş bir slot aranır. Bulunan slot namlu ucundan (`barrel_tip`) başlatılır ve namlu yönüne (`dir`) `BULLET_SPEED` kadar hız verilir.

### Mermi Hareketi ve Çarpışma (`UpdateBullets`)

Her kare mermiye yerçekimi uygulanır (`velocity.y -= GRAVITY * dt`), ardından konum hıza göre güncellenir. Sonra her aktif nesneyle mesafe hesaplanır; mermi ile nesne çakışırsa:

- **Cam ise** → nesne silinir (kırılır)
- **Diğerleri** → mermi kütlesi ile nesne kütlesi oranında momentum transferi yapılır; yanındaki nesnelere basınç dalgası uygulanır

### Nesne Fiziği (`UpdateObjectPhysics`)

Her kare nesneye:
1. Yerçekimi (y hızını aşağı çeker)
2. Hava direnci (yatay hızı yavaşlatır)
3. Zemin / masa yüzey çarpışması uygulanır

Yüzey çarpışmasında nesne yavaşsa durur (`on_ground = true`), hızlıysa sekme katsayısıyla geri seker.

### Nesne Çarpışması (`SolveObjectCollisions`)

İki nesne çakışıyorsa aralarındaki mesafe ve kütleye göre bir **dürtü (impulse)** hesaplanır:

```
J = (1 + e) × göreli_hız / (1/m1 + 1/m2)
```

Bu formülle her iki nesneye de zıt yönlerde hız eklenir ve çakışma miktarı kadar birbirinden uzaklaştırılır.
