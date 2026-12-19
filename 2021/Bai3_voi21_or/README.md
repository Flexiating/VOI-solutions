# VOI 21 Bài 3 - Phép toán OR

Đề bài: [https://oj.vnoi.info/problem/voi21_or](https://oj.vnoi.info/problem/voi21_or) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Gọi cnt[mask] = số a_i là tập con của mask (tính bằng tổng trên tập con – SOS DP, 20 bit). Khi đó C(cnt[mask], k) = số bộ k chỉ số có OR là tập con của mask. Lấy hiệu trên tập con (Möbius ngược) được f[v] = số bộ có OR đúng bằng v. Đáp số = Σ f[v] với L ≤ v ≤ R và v chia hết cho 3. O(20 · 2^20).

Sub 1: thử mọi tập con.

## Trạng thái

- Subtask có code: `sub1,sub5`
- Đã kiểm tra: mau+trau DP(300x2)+lon
- Ghi chú: SOS + Mobius

## File

- `OR.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2021/Bai3_voi21_or 300
```
