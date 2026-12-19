# VOI 08 Bài 3 - Quà tết

Đề bài: [https://oj.vnoi.info/problem/nkgifts](https://oj.vnoi.info/problem/nkgifts) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Không cần mô phỏng cả tấm bánh, chỉ cần theo dõi ô có đồng xu: hàng r, cột c, tầng l (tính từ trên) trong chồng cao h, cạnh S.

Cắt ngang: ô ở nửa trên giữ nguyên chỗ nhưng nằm dưới h tầng mới (l += h); ô ở nửa dưới bị lật lên trên: l = h − 1 − l, r = S − 1 − r. Chiều cao nhân đôi. Cắt dọc tương tự: ô nửa trái bị lật lên: l = H − 1 − l, cột lấy đối xứng; ô nửa phải: l += H. Sau k lần, số thứ tự khách là l + 1.

Số tầng có thể tới 4^40 = 2^80 nên dùng __int128.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau mo phong luoi(500)+k=40
- Ghi chú: theo doi mot o, __int128

## File

- `NKGIFTS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2008/Bai3_nkgifts 300
```
