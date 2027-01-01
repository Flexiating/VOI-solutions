# VOI-solutions

Lời giải 125 bài thi chọn học sinh giỏi Quốc gia môn Tin học (VOI) từ 2005 đến 2027, viết bằng C++17.

## Cấu trúc

- `<năm>/Bai<k>_<mã>/`: một bài. Gồm lời giải `<MÃ>.cpp`, `trau.cpp`, `sinh.cpp`, có thể có `checker.cpp`, và `README.md` hướng dẫn.
- Lời giải chia `namespace sub1`, `sub2`, … theo subtask; `main` chọn subtask theo giới hạn.
- Đề bài không có trong repo. Mỗi bài có link tới VNOJ; riêng VOI 2027 link tới trang Minhfxb CP.

## Đối chiếu với trâu

```bash
tools/stress.sh 2026/Bai1_voi26_light 300        # tự chọn subtask theo test
tools/stress.sh 2026/Bai1_voi26_light 300 sub1   # ép chạy một subtask (biên dịch với -DFORCE=sub1)
```

Mặc định dùng `g++-16`; đổi bằng biến `CXX`, ví dụ `CXX=g++ tools/stress.sh ...`.

## Danh sách bài

### 2027

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Công việc](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-task) | [Bai1_voi27_task](2027/Bai1_voi27_task) | `sub1,sub23,sub4` | mau+trau(400x3)+lon 0.05s | hang doi don dieu |
| [Bài 2 – Thao tác xâu](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-string) | [Bai2_voi27_string](2027/Bai2_voi27_string) | `sub2,sub5` | mau+trau(400x2)+lon 0.9s | cay ben vung + bam, offline |
| [Bài 3 – Kẹo may mắn](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-lkcandy) | [Bai3_voi27_lkcandy](2027/Bai3_voi27_lkcandy) | `sub12,sub6` | mau+trau(1000x2)+lon 1.1s (5 truong hop N = 200000) | Hall/Konig + heap |
| [Bài 4 – Du lịch](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-trip) | [Bai4_voi27_trip](2027/Bai4_voi27_trip) | `sub13,sub4` | mau+trau(400x2)+lon 0.05s | duong kinh cay |
| [Bài 5 – Trang trí](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-decor) | [Bai5_voi27_decor](2027/Bai5_voi27_decor) | `sub12,sub5` | mau+trau(400x2)+lon 0.03s | hai dai luong bat bien |
| [Bài 6 – Phần thưởng](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-bonus) | [Bai6_voi27_bonus](2027/Bai6_voi27_bonus) | `sub1,full` | mau+trau(300)+6 bang cho san: T >= G | luyen kim, khong chung minh toi uu; checker |

### 2026

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Dãy đèn](https://oj.vnoi.info/problem/voi26_light) | [Bai1_voi26_light](2026/Bai1_voi26_light) | `sub1,sub23,sub4` | mau+trau(300x4)+test lon 0.4s | sub4: BFS chung, z<=20 (kiem bang may) |
| [Bài 2 – Quà Noel](https://oj.vnoi.info/problem/voi26_gift) | [Bai2_voi26_gift](2026/Bai2_voi26_gift) | `sub1,sub3,sub5` | mau+trau(300x3) | persistent seg theo T |
| [Bài 3 – Bài đăng](https://oj.vnoi.info/problem/voi26_post) | [Bai3_voi26_post](2026/Bai3_voi26_post) | `sub3,sub6` | mau+trau(400x2)+lon 0.64s | good subsegments |
| [Bài 4 – Tất niên](https://oj.vnoi.info/problem/voi26_tet) | [Bai4_voi26_tet](2026/Bai4_voi26_tet) | `sub123,sub4` | mau+trau(400x2)+lon 0.57s | AGC019B + DSU nguoc |
| [Bài 5 – Cây thông](https://oj.vnoi.info/problem/voi26_pine) | [Bai5_voi26_pine](2026/Bai5_voi26_pine) | `sub1,sub5` | mau+trau(400x2)+lon 0.56s | HLD max + BIT |
| [Bài 6 – Cắm trại](https://oj.vnoi.info/problem/voi26_camp) | [Bai6_voi26_camp](2026/Bai6_voi26_camp) | `full` | mau + 5 subtask co A: du diem | Steiner, checker |

### 2025

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Người giao hàng](https://oj.vnoi.info/problem/voi25_ship) | [Bai1_voi25_ship](2025/Bai1_voi25_ship) | `sub124,sub5` | mau+trau(400x2)+lon 0.04s | binary lifting |
| [Bài 2 – Lập trình Robot AI](https://oj.vnoi.info/problem/voi25_roai) | [Bai2_voi25_roai](2025/Bai2_voi25_roai) | `sub123,sub45` | mau+trau hinh hoc(400x2)+lon 0.64s | quet su kien |
| [Bài 3 – Số nguyên dương](https://oj.vnoi.info/problem/voi25_pnum) | [Bai3_voi25_pnum](2025/Bai3_voi25_pnum) | `sub1,sub7` | mau+trau(200x2)+lon 0.43s | digit dp moment |
| [Bài 4 – Vòng tròn](https://oj.vnoi.info/problem/voi25_cycle) | [Bai4_voi25_cycle](2025/Bai4_voi25_cycle) | `sub1234,sub6` | mau+trau(400x2)+lon 0.1s | median + BIT |
| [Bài 5 – Hai dãy số](https://oj.vnoi.info/problem/voi25_tseq) | [Bai5_voi25_tseq](2025/Bai5_voi25_tseq) | `sub1,sub2,sub5` | mau+trau(400x3)+lon 0.97s | treap doan |
| [Bài 6 – Mã hóa dãy số](https://oj.vnoi.info/problem/voi25_encode) | [Bai6_voi25_encode](2025/Bai6_voi25_encode) | `sub4,sub5` | mau+trau(400x2)+lon 0.53s | SA counting |

### 2024

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Ba đường truyền điện](https://oj.vnoi.info/problem/voi24_three) | [Bai1_voi24_three](2024/Bai1_voi24_three) | `sub1,sub6` | mau+trau(400+300 thua)+lon 0.52s | bestWithRow |
| [Bài 2 – Cải thiện đánh giá](https://oj.vnoi.info/problem/voi24_impeval) | [Bai2_voi24_impeval](2024/Bai2_voi24_impeval) | `sub1,sub5` | mau+trau Floyd(500x2) | dominance |
| [Bài 3 – Thu mua nông sản](https://oj.vnoi.info/problem/voi24_fbuy) | [Bai3_voi24_fbuy](2024/Bai3_voi24_fbuy) | `sub1234,sub7` | mau+trau(400x2)+lon 0.18s | BIT Euler + HLD theo loai |
| [Bài 4 – Sản xuất gỗ](https://oj.vnoi.info/problem/voi24_wpro) | [Bai4_voi24_wpro](2024/Bai4_voi24_wpro) | `sub2,sub7` | mau(3)+trau Dijkstra trang thai(300x2) | DP + extgcd |
| [Bài 5 – Mạng truyền tin](https://oj.vnoi.info/problem/voi24_netw) | [Bai5_voi24_netw](2024/Bai5_voi24_netw) | `sub1,sub6` | mau+trau(400x2)+lon 0.18s | KRT + centroid |
| [Bài 6 – Bài tập đêm giáng sinh](https://oj.vnoi.info/problem/voi24_noel) | [Bai6_voi24_noel](2024/Bai6_voi24_noel) | `sub1,sub5` | mau+trau(400x2)+doi chieu vung xa(1800 truy van)+lon 0.6s | Fibonacci + lifting |

### 2023

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Chuỗi ADN](https://oj.vnoi.info/problem/voi23_adn) | [Bai1_voi23_adn](2023/Bai1_voi23_adn) | `sub12,sub5` | mau+trau(400x2)+lon | DP loi |
| [Bài 2 – Thu nhập ổn định](https://oj.vnoi.info/problem/voi23_income) | [Bai2_voi23_income](2023/Bai2_voi23_income) | `sub1,sub5` | mau+trau(500x2)+lon 0.2s | BFS nguoc + segtree xoa |
| [Bài 3 – Năng lượng tối thiểu](https://oj.vnoi.info/problem/voi23_robot) | [Bai3_voi23_robot](2023/Bai3_voi23_robot) | `sub3,sub6` | mau+trau(500x2)+doi chieu W=15 L=200 (40 bo)+lon 0.4s | profile cot + multiset |
| [Bài 4 – Nhà gỗ](https://oj.vnoi.info/problem/voi23_whome) | [Bai4_voi23_whome](2023/Bai4_voi23_whome) | `sub1,sub4` | mau(2)+trau khong gia su lien tiep(400x2)+lon | DP bitmask |
| [Bài 5 – Thiết bị thông minh](https://oj.vnoi.info/problem/voi23_sdev) | [Bai5_voi23_sdev](2023/Bai5_voi23_sdev) | `sub1,sub6` | mau+trau(400x2)+lon 0.5s | chat nhi phan + quet duong |
| [Bài 6 – Canh tác lương thực](https://oj.vnoi.info/problem/voi23_food) | [Bai6_voi23_food](2023/Bai6_voi23_food) | `sub2,sub6` | mau+trau(500x2)+doi chieu sub2 (N=300,S=500)+lon 0.15s | DP DFS order + D&C |

### 2022

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Chọn cặp](https://oj.vnoi.info/problem/voi22_pair) | [Bai1_voi22_pair](2022/Bai1_voi22_pair) | `sub1,sub5` | mau+trau(500x2)+lon 0.75s | duong di + tham lam |
| [Bài 2 – Đặc trưng đồ thị](https://oj.vnoi.info/problem/voi22_graph) | [Bai2_voi22_graph](2022/Bai2_voi22_graph) | `sub1,sub4` | mau+trau liet ke do thi(400x2) | DP |
| [Bài 3 – Kết nối internet](https://oj.vnoi.info/problem/voi22_internet) | [Bai3_voi22_internet](2022/Bai3_voi22_internet) | `sub1,sub4` | mau+trau Prim(500x2)+lon 0.22s | Manhattan MST |
| [Bài 4 – Đoạn số](https://oj.vnoi.info/problem/voi22_sseq) | [Bai4_voi22_sseq](2022/Bai4_voi22_sseq) | `sub2,sub4` | mau+trau(500x2)+lon | segtree quet |
| [Bài 5 – Phần mềm vẽ](https://oj.vnoi.info/problem/voi22_paint) | [Bai5_voi22_paint](2022/Bai5_voi22_paint) | `sub2,sub4` | mau+trau tap chua diem(600x2)+lon 0.4s | quet duong dinh vi diem |
| [Bài 6 – Xây dựng ma trận](https://oj.vnoi.info/problem/voi22_matrix) | [Bai6_voi22_matrix](2022/Bai6_voi22_matrix) | `sub1,sub4` | mau(2)+trau tham lam(300x2)+doi chieu sang toi 2e6 | Lucy + xor |

### 2021

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Tặng quà](https://oj.vnoi.info/problem/voi21_noel) | [Bai1_voi21_noel](2021/Bai1_voi21_noel) | `sub2,sub3` | mau+trau(400x2)+lon 0.31s | LCS thua |
| [Bài 2 – Mạng truyền thông](https://oj.vnoi.info/problem/voi21_comnet) | [Bai2_voi21_comnet](2021/Bai2_voi21_comnet) | `sub1,sub5` | mau+trau(400x2)+lon | DP cay Steiner |
| [Bài 3 – Phép toán OR](https://oj.vnoi.info/problem/voi21_or) | [Bai3_voi21_or](2021/Bai3_voi21_or) | `sub1,sub5` | mau+trau DP(300x2)+lon | SOS + Mobius |
| [Bài 4 – Phần thưởng](https://oj.vnoi.info/problem/voi21_bonus) | [Bai4_voi21_bonus](2021/Bai4_voi21_bonus) | `sub1,sub3` | mau+trau DFS(500x2)+ep nhanh bac lon(300)+lon 0.5s | trie + chia can |
| [Bài 5 – Rút gọn ma trận](https://oj.vnoi.info/problem/voi21_rmat) | [Bai5_voi21_rmat](2021/Bai5_voi21_rmat) | `sub1,sub5` | mau+trau tim kiem tren ma tran(500x2)+trau 1 chieu(300)+lon 0.3s | doc lap hang/cot + 262144 |
| [Bài 6 – Chia nhóm](https://oj.vnoi.info/problem/voi21_teamup) | [Bai6_voi21_teamup](2021/Bai6_voi21_teamup) | `sub12,sub5` | mau+trau moi tap canh(500x2)+lon | do thi ham + theta |

### 2020

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Phần thưởng](https://oj.vnoi.info/problem/voi20_bonus) | [Bai1_voi20_bonus](2020/Bai1_voi20_bonus) | `sub3` | mau+trau de quy(400)+lon | DP doan |
| [Bài 2 – Đi xe buýt](https://oj.vnoi.info/problem/voi20_bus) | [Bai2_voi20_bus](2020/Bai2_voi20_bus) | `sub2,sub4` | mau+trau moi cap nguong(600x2)+lon | D&C + DSU hoan tac |
| [Bài 3 – Các chòm sao](https://oj.vnoi.info/problem/voi20_stars) | [Bai3_voi20_stars](2020/Bai3_voi20_stars) | `sub12,sub4` | mau+trau dem o(500x2)+lon | dung lai da giac + quet |
| [Bài 4 – Giàn đèn](https://oj.vnoi.info/problem/voi20_light) | [Bai4_voi20_light](2020/Bai4_voi20_light) | `sub1,sub3` | mau+trau moi so lan bam(500x2)+lon | tham lam bi ep |
| [Bài 5 – Tòa nhà](https://oj.vnoi.info/problem/voi20_building) | [Bai5_voi20_building](2020/Bai5_voi20_building) | `sub1,sub3` | mau+trau xoa tung canh(600x2)+lon | cau |
| [Bài 6 – Động đất](https://oj.vnoi.info/problem/voi20_equake) | [Bai6_voi20_equake](2020/Bai6_voi20_equake) | `sub3` | mau+trau moi tap(500)+checker ke hoach+lon | DP cai tui tren cay |

### 2019

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Năng lượng mặt trời](https://oj.vnoi.info/problem/voi19_solpin) | [Bai1_voi19_solpin](2019/Bai1_voi19_solpin) | `sub1,sub3` | mau+trau tung lenh(400x2)+lon | dich vong + tong tien to |
| [Bài 2 – Tập thể dục](https://oj.vnoi.info/problem/voi19_workout) | [Bai2_voi19_workout](2019/Bai2_voi19_workout) | `sub5` | mau+trau moi duong/gio(500)+lon | DP 3^5 tren DAG |
| [Bài 3 – Số siêu đối xứng](https://oj.vnoi.info/problem/voi19_aspal) | [Bai3_voi19_aspal](2019/Bai3_voi19_aspal) | `sub1,sub4` | mau+trau hoan vi(300x2)+lon 50000 chu so | du mod 4 + digit DP theo lop |
| [Bài 4 – Nén xâu](https://oj.vnoi.info/problem/voi19_comstr) | [Bai4_voi19_comstr](2019/Bai4_voi19_comstr) | `sub1,sub3` | mau+trau moi cach doi(500x2) | gom theo nguon + tham lam |
| [Bài 5 – Thử nghiệm robot](https://oj.vnoi.info/problem/voi19_robot) | [Bai5_voi19_robot](2019/Bai5_voi19_robot) | `sub1,sub4` | mau+trau tim moi duong(900x2)+lon | plug DP 3 hang |
| [Bài 6 – Thiết kế đường điện](https://oj.vnoi.info/problem/voi19_efill) | [Bai6_voi19_efill](2019/Bai6_voi19_efill) | `sub1,sub4` | mau+trau tam phan 4 chieu(120x2)+hinh vuong lon | Melzak |

### 2018

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Robot](https://oj.vnoi.info/problem/voi18_robot) | [Bai1_voi18_robot](2018/Bai1_voi18_robot) | `sub1,sub2` | mau+trau mo phong(600x2)+lon | chu trinh trang thai |
| [Bài 2 – Dòng xe vào bến](https://oj.vnoi.info/problem/voi18_queue) | [Bai2_voi18_queue](2018/Bai2_voi18_queue) | `sub1,sub4` | mau+trau Kuhn(500x2)+lon | chat nhi phan + tham lam |
| [Bài 3 – Trò chơi khối hộp](https://oj.vnoi.info/problem/voi18_blgame) | [Bai3_voi18_blgame](2018/Bai3_voi18_blgame) | `sub1,sub4` | mau+trau BFS tap o(500x2)+lon 124MB | BFS 6 huong dat |
| [Bài 4 – Phần thưởng](https://oj.vnoi.info/problem/voi18_bonus) | [Bai4_voi18_bonus](2018/Bai4_voi18_bonus) | `sub1,sub4` | mau+trau danh dau(500x2) | bao ham loai tru |
| [Bài 5 – Người đặc biệt](https://oj.vnoi.info/problem/voi18_specone) | [Bai5_voi18_specone](2018/Bai5_voi18_specone) | `sub1,sub3` | mau+trau lap den on dinh(500x2) | lan truyen dem K |
| [Bài 6 – Dãy xấp xỉ tăng](https://oj.vnoi.info/problem/voi18_sequence) | [Bai6_voi18_sequence](2018/Bai6_voi18_sequence) | `sub4,sub5` | mau+trau DP gia tri(500x2)+checker | slope trick |

### 2017

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Virus](https://oj.vnoi.info/problem/voi17_virus) | [Bai1_voi17_virus](2017/Bai1_voi17_virus) | `sub1,sub3` | mau+trau moi doan(300x2) | cua so theo do lech |
| [Bài 2 – Dãy Fibonacci](https://oj.vnoi.info/problem/voi17_fibseq) | [Bai2_voi17_fibseq](2017/Bai2_voi17_fibseq) | `sub3,sub6` | mau+trau tap con(400x2)+checker | Dirichlet tong tien to |
| [Bài 3 – Trò chơi](https://oj.vnoi.info/problem/voi17_bgame) | [Bai3_voi17_bgame](2017/Bai3_voi17_bgame) | `sub2,sub3` | mau+trau moi tap canh Euler(500x2) | rung khung lon nhat + LCA max |
| [Bài 4 – Tàu điện ngầm](https://oj.vnoi.info/problem/voi17_metro) | [Bai4_voi17_metro](2017/Bai4_voi17_metro) | `sub3` | mau+trau Bellman-Ford trang thai canh(500) | Dijkstra chi phi tach |
| [Bài 5 – Xâu đối xứng](https://oj.vnoi.info/problem/voi17_qpalin) | [Bai5_voi17_qpalin](2017/Bai5_voi17_qpalin) | `sub5` | mau+trau liet ke(500) | DP mat na + __int128 |
| [Bài 6 – Đường cao tốc](https://oj.vnoi.info/problem/voi17_highway) | [Bai6_voi17_highway](2017/Bai6_voi17_highway) | `sub1,sub3` | trau moi cap(900x2)+checker+luoi 2e5 dinh | quet + helper |

### 2016

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – SEQ198](https://oj.vnoi.info/problem/seq198) | [Bai1_seq198](2016/Bai1_seq198) | `sub1,sub2` | mau+trau tap con(500x2) | DP khoi 9 mat na |
| [Bài 2 – Hậu cần](https://oj.vnoi.info/problem/vohaucan) | [Bai2_vohaucan](2016/Bai2_vohaucan) | `sub1,sub2` | mau+trau thu moi n(600x2)+doi chieu sub1/sub2 400 test lon | jeep + gop buoc |
| [Bài 3 – Mã thẻ công dân](https://oj.vnoi.info/problem/idcode) | [Bai3_idcode](2016/Bai3_idcode) | `sub3` | mau+checker mo phong nhan(500)+lon 2e6 canh | LexBFS trie; chi dam bao nhan KHONG GIAM - neu VNOJ cham chat co the sai |
| [Bài 4 – Trại bò tót](https://oj.vnoi.info/problem/rbull) | [Bai4_rbull](2016/Bai4_rbull) | `sub1,sub3` | mau+trau moi tam/ban kinh(500x2)+checker+lon | BFS trung diem + toa do xoay |
| [Bài 5 – Tạo đề thi](https://oj.vnoi.info/problem/voiexam) | [Bai5_voiexam](2016/Bai5_voiexam) | `sub2` | mau+trau quay lui(500)+checker cu phap/gia tri | ghep cap Kuhn |
| [Bài 6 – Đốn Cây](https://oj.vnoi.info/problem/vodoncay) | [Bai6_vodoncay](2016/Bai6_vodoncay) | `sub3` | mau+trau BFS bitmask(600)+checker mo phong+n=4e6 | domino + DP + thu tu cua |

### 2015

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Ruộng bậc thang](https://oj.vnoi.info/problem/tfield) | [Bai1_tfield](2015/Bai1_tfield) | `sub3` | mau+trau thu moi tap doi mau(500) | sap theo dien tich + hai con tro |
| [Bài 2 – Chìa khóa mã số](https://oj.vnoi.info/problem/cryptkey) | [Bai2_cryptkey](2015/Bai2_cryptkey) | `sub2` | mau+trau dong tap(600) | dan phan phoi: gcd theo tung p^e |
| [Bài 3 – Kế hoạch cải tổ](https://oj.vnoi.info/problem/reform) | [Bai3_reform](2015/Bai3_reform) | `sub3` | mau+trau thu het(500)+lon | cau + dem theo so thanh phan |
| [Bài 4 – Cắt hình](https://oj.vnoi.info/problem/mincut) | [Bai4_mincut](2015/Bai4_mincut) | `sub2,sub3` | mau+trau(400x2)+1e6 truy van 0.1s | tien to 2D + chat nhi phan |
| [Bài 5 – Chia phần](https://oj.vnoi.info/problem/vodivide) | [Bai5_vodivide](2015/Bai5_vodivide) | `sub3` | mau+trau DP(600)+checker | Hall + heap; bang a coi Son duoc chon |
| [Bài 6 – Cây hoán vị](https://oj.vnoi.info/problem/voitsort) | [Bai6_voitsort](2015/Bai6_voitsort) | `sub1,sub3` | mau+trau(500x3)+n=1000 k=1e6 | 231-avoiding, dem tien to Catalan mod 2^64 |

### 2014

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Con đường Tùng Trúc](https://oj.vnoi.info/problem/minroad) | [Bai1_minroad](2014/Bai1_minroad) | `sub2,sub3` | mau+trau(500x3) | hai con tro |
| [Bài 2 – Dãy con chung bội hai dài nhất](https://oj.vnoi.info/problem/lcs2x) | [Bai2_lcs2x](2014/Bai2_lcs2x) | `sub3` | mau+trau bitmask(600) | kieu LCIS O(mn) |
| [Bài 3 – Mạng truyền thông](https://oj.vnoi.info/problem/aznet) | [Bai3_aznet](2014/Bai3_aznet) | `sub3` | mau+trau tap con(600)+checker | matroid: doan [kmin,kmax] |
| [Bài 4 – Trò Chơi Với Những Viên Bi](https://oj.vnoi.info/problem/ballgmvn) | [Bai4_ballgmvn](2014/Bai4_ballgmvn) | `sub3` | mau+trau(600)+checker+N=2000 | chuan hoa huong quanh tung diem |
| [Bài 5 – Chất Lượng Dịch Vụ](https://oj.vnoi.info/problem/qos) | [Bai5_qos](2014/Bai5_qos) | `sub3` | mau+trau DFS(600)+lon | phi du + dem DP + di theo k |
| [Bài 6 – Chọn Công Việc](https://oj.vnoi.info/problem/jobset) | [Bai6_jobset](2014/Bai6_jobset) | `sub3` | mau+trau bitmask(600)+lon | maximum closure / Dinic |

### 2013

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Phần thưởng](https://oj.vnoi.info/problem/bonus13) | [Bai1_bonus13](2013/Bai1_bonus13) | `sub1` | mau+trau(150) | mat na 64 bit; coi quan khong chan nhau (theo dinh nghia de) |
| [Bài 2 – Trao đổi thông tin](https://oj.vnoi.info/problem/message1) | [Bai2_message1](2013/Bai2_message1) | `sub3` | mau+trau(500); ~0.4s/test 100x100 ngau nhien | do lech + histogram; gia su M <= 100 |
| [Bài 3 – Mạng truyền thông](https://oj.vnoi.info/problem/comnet) | [Bai3_comnet](2013/Bai3_comnet) | `sub3` | mau+trau liet ke cay khung(500)+M=1e6 Q=30 0.18s | DSU canh nhe hon; gia dinh doc lap |
| [Bài 4 – Trộn xâu](https://oj.vnoi.info/problem/stmerge) | [Bai4_stmerge](2013/Bai4_stmerge) | `sub2` | mau+trau bitmask(500)+1000x1000 | DP 2 trang thai |
| [Bài 5 – Hành trình du lịch](https://oj.vnoi.info/problem/tours13) | [Bai5_tours13](2013/Bai5_tours13) | `sub3` | mau+trau Floyd(500)+n=1000 m=1e5 | Dijkstra tu moi dinh + cat som |
| [Bài 6 – Sản xuất đồ chơi](https://oj.vnoi.info/problem/organ) | [Bai6_organ](2013/Bai6_organ) | `sub3` | mau+trau(500)+10 test n=200 | so Euler + DP chia lo, so lon |

### 2012

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Khoảng cách Hamming](https://oj.vnoi.info/problem/ham12) | [Bai1_ham12](2012/Bai1_ham12) | `sub2` | mau+trau(500)+worst 0.05s | nhan doi xau vong |
| [Bài 2 – Hành trình du lịch](https://oj.vnoi.info/problem/travel12) | [Bai2_travel12](2012/Bai2_travel12) | `sub3` | mau+trau+checker(600)+do thi khong C4 4514 dinh | xep hang theo bac O(m sqrt m) |
| [Bài 3 – Điều động](https://oj.vnoi.info/problem/move12) | [Bai3_move12](2012/Bai3_move12) | `sub2` | mau+trau hoan vi(500)+n=1e4 | chat nhi phan + tham lam heap |
| [Bài 4 – Bản vanxơ Fibonacci](https://oj.vnoi.info/problem/fibval) | [Bai4_fibval](2012/Bai4_fibval) | `sub2` | mau+trau(400)+tu kiem cong thuc L 65..400 | chu ky Pisano 16 + Fine-Wilf |
| [Bài 5 – Robocon](https://oj.vnoi.info/problem/robocon) | [Bai5_robocon](2012/Bai5_robocon) | `sub3` | mau+trau BFS cap(400)+n=500 | bitset theo hang |
| [Bài 6 – Qua cầu](https://oj.vnoi.info/problem/cross12) | [Bai6_cross12](2012/Bai6_cross12) | `sub2` | mau+trau Dijkstra trang thai(500)+lon | tham lam qua cau + den pin |

### 2011

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Phần thưởng](https://oj.vnoi.info/problem/bonus) | [Bai1_bonus](2011/Bai1_bonus) | `sub2` | mau+trau(500) | tong tien to 2D |
| [Bài 2 – Hình chữ nhật bốn màu](https://oj.vnoi.info/problem/colorec) | [Bai2_colorec](2011/Bai2_colorec) | `sub2` | mau+trau(400)+n=1e5 0.15s | cap cot + dem cap mau |
| [Bài 3 – Hàng cây](https://oj.vnoi.info/problem/treeline) | [Bai3_treeline](2011/Bai3_treeline) | `sub2` | mau+trau(400) | tranh 321: hau to tang + Catalan mod 1e9 qua thua so nguyen to |
| [Bài 4 – Nối điểm đen trắng](https://oj.vnoi.info/problem/bwpoints) | [Bai4_bwpoints](2011/Bai4_bwpoints) | `sub2` | mau+trau DP(500) | tham lam cap ke nhau |
| [Bài 5 – Trò chơi chẵn lẻ](https://oj.vnoi.info/problem/parigame) | [Bai5_parigame](2011/Bai5_parigame) | `sub2` | mau+trau de quy(500) | tro choi het nuoc thi thua, DP chan le |
| [Bài 6 – Nâng cấp mạng](https://oj.vnoi.info/problem/upgranet) | [Bai6_upgranet](2011/Bai6_upgranet) | `sub2` | mau+trau Floyd max-min(500) | cay khung lon nhat + LCA min |

### 2010

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Dãy con chung không liền kề dài nhất](https://oj.vnoi.info/problem/lnacs) | [Bai1_lnacs](2010/Bai1_lnacs) | `sub1` | mau+trau bitmask(500) | LCS bien the |
| [Bài 2 – Ổn định](https://oj.vnoi.info/problem/stable) | [Bai2_stable](2010/Bai2_stable) | `sub1` | mau+trau liet ke duong(500) | BFS dem duong, bo canh trung |
| [Bài 3 – Mã số thuế](https://oj.vnoi.info/problem/taxid) | [Bai3_taxid](2010/Bai3_taxid) | `sub2` | mau+trau liet ke(500) | dem chu so + chat nhi phan; doc c den het file |

### 2009

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Trò chơi với băng số](https://oj.vnoi.info/problem/linegame) | [Bai1_linegame](2009/Bai1_linegame) | `sub2` | mau+trau bitmask(500) | DP 2 trang thai |
| [Bài 2 – Nút st - xung yếu](https://oj.vnoi.info/problem/stnode) | [Bai2_stnode](2009/Bai2_stnode) | `sub2` | mau+trau bo tung dinh(600) | duong s-t + loang theo far |
| [Bài 3 – Đường lên Bái Đính](https://oj.vnoi.info/problem/pagoda) | [Bai3_pagoda](2009/Bai3_pagoda) | `sub2` | mau+trau hoan vi(800+600 co dap an)+n=2e5 | thu tien to dai nhat + dung khoi bang so sanh manh/bam |

### 2008

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Trò chơi với dãy số](https://oj.vnoi.info/problem/nksgame) | [Bai1_nksgame](2008/Bai1_nksgame) | `sub2` | mau+trau(500) | sap + chat nhi phan |
| [Bài 2 – Lò cò](https://oj.vnoi.info/problem/nkjump) | [Bai2_nkjump](2008/Bai2_nkjump) | `sub2` | mau+trau(500) | DP tren DAG, j khac i |
| [Bài 3 – Quà tết](https://oj.vnoi.info/problem/nkgifts) | [Bai3_nkgifts](2008/Bai3_nkgifts) | `sub2` | mau+trau mo phong luoi(500)+k=40 | theo doi mot o, __int128 |

### 2007

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Dãy con không giảm dài nhất](https://oj.vnoi.info/problem/qbmseq) | [Bai1_qbmseq](2007/Bai1_qbmseq) | `sub1` | mau+trau(500) | so tam giac: 8x+1 chinh phuong |
| [Bài 2 – Siêu thị may mắn](https://oj.vnoi.info/problem/qbmarket) | [Bai2_qbmarket](2007/Bai2_qbmarket) | `sub2` | mau+trau(500)+n=500 s=1e5 | balo dem tong truot; long long, gia su vua 64 bit |
| [Bài 3 – Robot cứu hỏa](https://oj.vnoi.info/problem/qbrobot) | [Bai3_qbrobot](2007/Bai3_qbrobot) | `sub2` | mau+trau liet ke duong(600) | DAG duong nhanh nhat + chat nhi phan w |

### 2006

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Chọn ô](https://oj.vnoi.info/problem/qbselect) | [Bai1_qbselect](2006/Bai1_qbselect) | `sub2` | mau+trau bitmask(500) | DP mat na 4 bit |
| [Bài 2 – Quân tượng](https://oj.vnoi.info/problem/qbbishop) | [Bai2_qbbishop](2006/Bai2_qbbishop) | `sub2` | mau+trau lap(500) | BFS truot cheo |
| [Bài 3 – Kênh xung yếu](https://oj.vnoi.info/problem/qbcirarc) | [Bai3_qbcirarc](2006/Bai3_qbcirarc) | `sub2` | mau+trau liet ke chu trinh(600)+n=1000 m=2e4 | mot chu trinh + thu bo tung canh; -1 khi khong co |
| [Bài 4 – Biến đổi bảng](https://oj.vnoi.info/problem/qbchange) | [Bai4_qbchange](2006/Bai4_qbchange) | `sub2` | mau+trau vet can(400)+10x10 | buoc an toan + re nhanh + nho trang thai |
| [Bài 5 – Mạng máy tính](https://oj.vnoi.info/problem/nkonearc) | [Bai5_nkonearc](2006/Bai5_nkonearc) | `sub2` | mau+trau them moi canh(400)+checker | SCC chuoi -> luon YES, noi cuoi ve dau |
| [Bài 6 – Đường đi trên lưới](https://oj.vnoi.info/problem/nkpath) | [Bai6_nkpath](2006/Bai6_nkpath) | `sub2` | mau+trau DFS(400)+100x100 0.09s | DP dem duong gcd |
| [Bài 7 – Dãy con dài nhất](https://oj.vnoi.info/problem/nkmaxseq) | [Bai7_nkmaxseq](2006/Bai7_nkmaxseq) | `sub2` | mau+trau(600) | min tien to / max hau to + hai con tro |

### 2005

| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |
|---|---|---|---|---|
| [Bài 1 – Phân đoạn](https://oj.vnoi.info/problem/qbsegpar) | [Bai1_qbsegpar](2005/Bai1_qbsegpar) | `sub2` | mau+trau(800)+n=15000 0.06s | chat nhi phan + min/max so doan bang Fenwick |
| [Bài 2 – Pháo hoa](https://oj.vnoi.info/problem/qbfirewk) | [Bai2_qbfirewk](2005/Bai2_qbfirewk) | `sub2` | mau+trau liet ke(500)+n=30 m=32 | Burnside + automaton KMP; __int128 |
| [Bài 3 – Bộ sưu tập](https://oj.vnoi.info/problem/collect) | [Bai3_collect](2005/Bai3_collect) | `sub2` | mau+trau DFS(600) | BFS 125 trang thai; doc quy tac toi het file |
| [Bài 4 – Khuôn thép](https://oj.vnoi.info/problem/steel) | [Bai4_steel](2005/Bai4_steel) | `sub2` | mau+trau moi thu tu cat(400) | moi dinh: canh cat truoc tra phan keo dai |

## Nguồn

- Đề bài: kỳ thi VOI của Bộ Giáo dục và Đào tạo; bản đề trực tuyến trên [VNOJ](https://oj.vnoi.info), đề 2027 viết lại trên Minhfxb CP.
- Thư mục `tools/`: script đối chiếu, template, dữ liệu sinh README (`gen_readme.py`).
