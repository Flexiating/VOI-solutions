# VOI 15 Bài 2 - Chìa khóa mã số

Đề bài: [https://oj.vnoi.info/problem/cryptkey](https://oj.vnoi.info/problem/cryptkey) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

S là dàn (lattice) sinh bởi các a_i với hai phép gcd và lcm. Dàn ước số là dàn phân phối, nên mọi phần tử của S có dạng lcm của vài số, mỗi số là gcd của một tập con các a_i.

Phân tích k = ∏ p^e (chia thử tới 10^6). Với mỗi p^e: các gcd có thể dùng phải chia hết k; muốn có số mũ của p đúng bằng e mà vẫn nhỏ nhất có thể, lấy g_p = gcd của tất cả a_i chia hết cho p^e. Điều kiện: tồn tại a_i như vậy, g_p | k và p^(e+1) không chia hết g_p. Khi đủ mọi p thì k = lcm các g_p nên k ∈ S; thiếu một p thì không gcd nào đạt đúng số mũ đó. Riêng k = 1: cần gcd(tất cả) = 1.

Độ phức tạp O(√k + n·số thừa số nguyên tố) mỗi bộ.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau dong tap(600)
- Ghi chú: dan phan phoi: gcd theo tung p^e

## File

- `CRYPTKEY.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2015/Bai2_cryptkey 300
```
