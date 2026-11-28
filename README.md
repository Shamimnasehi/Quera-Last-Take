# Quera – Last Take (آخرین برداشت)

[English](#english) | [فارسی](#فارسی)

---

## English

### Problem

There are `n` support columns at positions `x_1 < x_2 < ... < x_n`. A panel of length `T` placed at `x` covers the closed interval `[x, x + T]`; a column at a position inside that interval (endpoints included) counts as under the panel. Panels may overlap.

Every panel must have **at least `k` columns** under it. The whole interval `[x_1, x_n]` must be covered.

For **every** `k` from `1` to `n`, print the minimum number of panels needed, or `-1` if it is impossible.

**Input**
- Line 1: `n` and `T` (`1 ≤ n ≤ 100000`, `1 ≤ T ≤ 10^9`)
- Line 2: `n` positions `x_i` (`0 ≤ x_i ≤ 10^9`, strictly increasing)

**Output**
- One line with `n` numbers: the answer for `k = 1, 2, ..., n`.

**Limits:** 1 s, 256 MB.

### Example

Input:
```
4 2
1 2 4 5
```
Output:
```
2 2 -1 -1
```
For `k = 2`, panels `[1, 3]` and `[3, 5]` are enough: the first covers columns 1 and 2, the second covers columns 3 and 4.

### Solution idea

For a fixed `k`, use a greedy cover. Keep `reach`, the right end of the already covered part `[x_1, reach]`. The next panel must start at some `a ≤ reach` (no gap), and we want `a + T` as large as possible.

- Let `p` be the last column with `x_p ≤ reach + T`. A valid panel's `k` columns are all among columns `≤ p`, so its leftmost column has index `≤ p − k + 1`.
- Among start columns `i ≤ p − k + 1` whose panel `[x_i, x_i + T]` holds at least `k` columns, take the largest `i`.
- The best start is `min(reach, x_i)`. If `x_i > reach`, the panel `[reach, reach + T]` still contains columns `i..p`, which is at least `k` columns.

No valid panel can reach further, so jumping as far as possible at each step is optimal. If a step cannot advance, the answer is `-1`.

To answer all `k`, go from `k = n` down to `1` and keep an ordered set (`std::set`) of start columns whose panel holds `≥ k` columns. This set only grows as `k` decreases.

### Complexity

An optimal cover never has a point under three panels, so it uses about `2n / k` panels at most. Summed over all `k`, that gives `O(n log n)` greedy steps, each costing `O(log n)`.

- Time: `O(n log² n)`
- Memory: `O(n)`

### Why `long long`

`x_i` and `T` can both be up to `10^9`, so `x_i + T` can reach `2·10^9`, which overflows a 32-bit `int`.

### Build and run

```bash
g++ -O2 -std=c++17 -o main main.cpp
./main < input.txt
```

---

## فارسی

[English](#english)

### صورت مسئله

`n` ستون در موقعیت‌های `x_1 < x_2 < ... < x_n` قرار دارند. پنلی به طول `T` که در `x` قرار بگیرد، بازه‌ی بسته‌ی `[x, x + T]` را می‌پوشاند و هر ستونی که در این بازه (با دو سرش) باشد، زیر پنل حساب می‌شود. پنل‌ها می‌توانند هم‌پوشانی داشته باشند.

زیر هر پنل باید **حداقل `k` ستون** باشد و کل بازه‌ی `[x_1, x_n]` باید پوشانده شود.

برای **همه‌ی** `k`ها از `1` تا `n`، حداقل تعداد پنل لازم را چاپ کنید. اگر ممکن نبود، `-1` چاپ کنید.

**ورودی**
- خط اول: `n` و `T` (`1 ≤ n ≤ 100000` و `1 ≤ T ≤ 10^9`)
- خط دوم: `n` موقعیت `x_i` (`0 ≤ x_i ≤ 10^9`، اکیداً صعودی)

**خروجی**
- یک خط شامل `n` عدد: جواب برای `k = 1, 2, ..., n`.

**محدودیت‌ها:** ۱ ثانیه، ۲۵۶ مگابایت.

### مثال

ورودی:
```
4 2
1 2 4 5
```
خروجی:
```
2 2 -1 -1
```
برای `k = 2` دو پنل `[1, 3]` و `[3, 5]` کافی‌اند: پنل اول روی ستون‌های ۱ و ۲ و پنل دوم روی ستون‌های ۳ و ۴ قرار دارد.

### ایده‌ی حل

برای یک `k` ثابت، پوشش را حریصانه می‌سازیم. `reach` انتهای راست بخش پوشانده‌شده‌ی `[x_1, reach]` است. پنل بعدی باید از نقطه‌ای مثل `a ≤ reach` شروع شود تا فاصله‌ای نماند، و می‌خواهیم `a + T` تا حد ممکن بزرگ باشد.

- فرض کنید `p` آخرین ستونی است که `x_p ≤ reach + T`. همه‌ی `k` ستونِ یک پنل معتبر از ستون‌های `≤ p` هستند، پس چپ‌ترین ستونش اندیس `≤ p − k + 1` دارد.
- از بین ستون‌های شروع `i ≤ p − k + 1` که پنل `[x_i, x_i + T]` آن‌ها حداقل `k` ستون دارد، بزرگ‌ترین `i` را برمی‌داریم.
- بهترین نقطه‌ی شروع `min(reach, x_i)` است. اگر `x_i > reach` باشد، پنل `[reach, reach + T]` هنوز ستون‌های `i..p` را دارد که حداقل `k` تا هستند.

هیچ پنل معتبری جلوتر نمی‌رسد، پس جلو رفتن به بیشترین مقدار ممکن در هر قدم بهینه است. اگر در قدمی نشود جلو رفت، جواب `-1` است.

برای جواب دادن به همه‌ی `k`ها، از `k = n` به سمت `1` می‌رویم و یک مجموعه‌ی مرتب (`std::set`) از ستون‌های شروعی نگه می‌داریم که پنلشان `≥ k` ستون دارد. با کم شدن `k` این مجموعه فقط بزرگ‌تر می‌شود.

### پیچیدگی

در پوشش بهینه هیچ نقطه‌ای زیر سه پنل نیست، پس حداکثر حدود `2n / k` پنل لازم است. جمع این روی همه‌ی `k`ها `O(n log n)` قدم حریصانه می‌شود که هر کدام `O(log n)` هزینه دارد.

- زمان: `O(n log² n)`
- حافظه: `O(n)`

### چرا `long long`

`x_i` و `T` هر دو می‌توانند تا `10^9` باشند، پس `x_i + T` تا `2·10^9` می‌رسد و از `int` سی‌ودو بیتی سرریز می‌کند.

### کامپایل و اجرا

```bash
g++ -O2 -std=c++17 -o main main.cpp
./main < input.txt
```
