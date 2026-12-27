# CineCore

CineCore là ứng dụng console C++ để quản lý phim, phòng chiếu, suất chiếu và khách hàng, thiết lập giá vé, mua vé và xem báo cáo doanh thu. Hướng dẫn này dùng cho Windows.

## 1. Lấy mã nguồn

Mở PowerShell ở thư mục muốn chứa dự án. Nhánh `develop` chứa mã console và solution Visual Studio.

```powershell
git clone --branch develop https://github.com/TGiang404/OOP_Cinema_Project.git
cd OOP_Cinema_Project
```

## 2. Chạy bằng VS Code

1. Cài VS Code và extension **C/C++** của Microsoft.
2. Cài MinGW-w64 để có trình biên dịch `g++`. Nếu dùng MSYS2, mở terminal **MSYS2 UCRT64** rồi chạy lệnh sau. [Hướng dẫn cài GCC cho VS Code](https://code.visualstudio.com/docs/cpp/config-mingw)

   ```bash
   pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
   ```

3. Thêm thư mục `bin` của MinGW-w64 vào `Path` của Windows. Với MSYS2 UCRT64 cài ở vị trí mặc định, đường dẫn là `C:\msys64\ucrt64\bin`. Mở lại VS Code rồi chạy `g++ --version` trong terminal để kiểm tra.
4. Chọn **File > Open Folder** và mở thư mục `OOP_Cinema_Project` chứa `CinemaProject.sln`. Mở terminal PowerShell của VS Code tại thư mục này và chạy:

   ```powershell
   $sources = Get-ChildItem -File -Filter '*.cpp' | Select-Object -ExpandProperty Name

   if (Select-String -LiteralPath 'CCinemaConsole.cpp' -Pattern '^\s*int\s+RunCinemaConsole\s*\(' -Quiet) {
       $sources = $sources | Where-Object { $_ -ne 'main.cpp' }
       'int RunCinemaConsole(); int main() { return RunCinemaConsole(); }' |
           g++ -std=c++11 -g $sources -x c++ - -o cinecore.exe
   } else {
       g++ -std=c++11 -g $sources -o cinecore.exe
   }

   if ($LASTEXITCODE -eq 0) { .\cinecore.exe }
   ```

Chạy xong, terminal sẽ hiển thị menu **CINECORE | CINEMA MANAGEMENT**. Khối lệnh tự chọn điểm khởi động phù hợp với phiên bản mã nguồn đang mở. File `cinecore.exe` được tạo trong thư mục dự án.

## 3. Chạy bằng Visual Studio 2022

Để chạy trực tiếp bằng solution, dùng bản mã nguồn có điểm khởi động `int main()` trong `CCinemaConsole.cpp`. Nếu chạy solution và chỉ thấy `0`, bản clone đang dùng điểm khởi động thử cũ. Hãy cập nhật nhánh `develop` sau khi thay đổi này có trên Git hoặc dùng hướng dẫn VS Code ở trên.

1. Trong **Visual Studio Installer**, cài workload **Desktop development with C++**. Kiểm tra đã chọn bộ công cụ **MSVC v143** và một **Windows SDK**. [Hướng dẫn cài C++ cho Visual Studio](https://learn.microsoft.com/en-us/cpp/build/vscpp-step-0-installation)
2. Mở [CinemaProject.sln](CinemaProject.sln) và chọn cấu hình **Debug** với nền tảng **x64**. Nếu cần, nhấp phải vào `CinemaProject` trong **Solution Explorer** và chọn **Set as Startup Project**.
3. Nhấn **Ctrl+Shift+B** để build solution, rồi nhấn **Ctrl+F5** để chạy console. Dùng **F5** khi cần debug.

## 4. Lưu và mở dữ liệu

CineCore dùng thư mục `data/` trong thư mục làm việc hiện tại. Hãy chạy từ thư mục gốc của dự án để cả hai IDE dùng cùng các tệp lưu. Trong Visual Studio, có thể đặt **Project Properties > Configuration Properties > Debugging > Working Directory** thành `$(ProjectDir)`.

- Trong console, chọn **8. Save or open data > Save to a file**. Nhập tên tệp hoặc nhấn Enter để dùng `cinecore.txt`. CineCore tự tạo `data/` nếu cần.
- Để mở, chọn **8. Save or open data > Open a saved file**, nhập một tên trong danh sách và xác nhận bằng `y`. Dữ liệu từ tệp sẽ thay thế phiên hiện tại.
- Để chạy thử với dữ liệu mẫu, chọn `cinemaTest.txt` trong danh sách khi mở tệp.
