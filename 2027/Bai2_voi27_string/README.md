# VOI 27 Bài 2 - Thao tác xâu

Đề bài: [https://staging.minhfxb-cp.pages.dev/problems/voi-2027-string](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-string) (đề không được chép vào repo này).

## Hướng dẫn

Đọc hết thao tác rồi sắp xếp mọi xâu một lần theo thứ tự từ điển (bằng nhau thì xét chỉ số). Sau đó duyệt lại các thao tác, dùng BIT đánh dấu những xâu đã có và nhị phân trên BIT để tìm xâu thứ k.

- Sub 2: N × Q ≤ 10⁷ nên lưu hẳn từng xâu.

- Sub 5: mỗi xâu là một phiên bản của cây phân đoạn bền vững, mỗi nút giữ mã băm của đoạn. Chuẩn bị sẵn nút "cả đoạn là ký tự c" cho mỗi c và mỗi độ dài 2^k, nên gán một đoạn chỉ tạo O(log N) nút. So sánh hai xâu: đi từ gốc xuống, băm con trái khác nhau thì rẽ trái, không thì rẽ phải, đến vị trí khác nhau đầu tiên. Tổng O(N + Q log Q log N).

## Trạng thái

- Subtask có code: `sub2,sub5`
- Đã kiểm tra: mau+trau(400x2)+lon 0.9s
- Ghi chú: cay ben vung + bam, offline

## File

- `STRING.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2027/Bai2_voi27_string 300
```
