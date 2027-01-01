# VOI 27 Bài 4 - Du lịch

Đề bài: [https://staging.minhfxb-cp.pages.dev/problems/voi-2027-trip](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-trip) (đề không được chép vào repo này).

## Hướng dẫn

Gọi h là khoảng cách từ s tới địa điểm xa nhất. Muốn thăm một cây con có m cạnh chứa s mà không phải quay về, chi phí ít nhất là 2m trừ độ sâu của cây con đó, nên tốt nhất là đi theo nhánh dài nhất. Nếu L ≤ h thì đi thẳng, thăm L + 1 nơi. Nếu L > h thì thăm h + 1 nơi trên nhánh dài nhất, rồi cứ thêm 2 đồng được 1 nơi: min(N, h + 1 + ⌊(L − h) / 2⌋).

- Sub 1, 3: BFS từ s trong từng kế hoạch để tìm h.

- Sub 4: địa điểm xa nhất luôn là một đầu đường kính, nên BFS từ hai đầu đường kính rồi trả lời O(1).

## Trạng thái

- Subtask có code: `sub13,sub4`
- Đã kiểm tra: mau+trau(400x2)+lon 0.05s
- Ghi chú: duong kinh cay

## File

- `TRIP.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2027/Bai4_voi27_trip 300
```
