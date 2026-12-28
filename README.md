# NTP-LabProjesi

Eskişehir Osmangazi Üniversitesi 2026-2027 Güz Dönemi (2. sınıf) Nesne Tabanlı Programlama Dönem Projesi

Ders Kayıt ve Not Sistemi


Eskişehir Osmangazi Üniversitesi Bilgisayar Mühendisliği Bölümü Nesne Tabanlı Programlama I dersi kapsamında geliştirilmiş, konsol tabanlı C++ dönem projesidir.

Özellikler

Öğrenci İşlemleri (StudentMenu): Ders listeleme, derse kaydolma (kontenjan, mükerrer kayıt ve kredi sınırı kontrolü), ders bırakma, kayıtlı dersleri ve notları görüntüleme.

Öğretim Elemanı İşlemleri (InstructorMenu): Sorumlu olunan dersleri listeleme, değerlendirme bileşeni ekleme (Exam, Homework, Project), notlandırma politikası değiştirme (LetterGrading, PassFailGrading), not girişini başlatma, not girme, notları kesinleştirme ve not listesini görüntüleme.

Tasarım ve Mimari:

Strategy Pattern: GradingPolicy arayüzü ile çalışma zamanında değiştirilebilir notlandırma politikaları.

Template Method: Assessment::validateScore() metodunun üst sınır için alt sınıflardaki getMaxScore() metodunu kullanması.

Hata Yönetimi: Exceptions.h içinde std::runtime_error türevli özel istisna sınıfları (CourseFull, DuplicateEnrollment, CreditLimit, InvalidWeight, InvalidStatus, InvalidScore, NotFound).

Proje Yapısı

Çekirdek Sınıflar: Department, Course, Enrollment, CourseStatus, User, Student, Instructor

Değerlendirme ve Politika: Assessment, Exam, Homework, Project, GradingPolicy, LetterGrading, PassFailGrading

Arayüz Katmanı: MainMenu, StudentMenu, InstructorMenu

Yardımcı Dosyalar: Exceptions.h, SearchUtil.h, ClearScreen.h

Derleme ve Çalıştırma

CMake ile (önerilen)

mkdir build && cd build
cmake ..
cmake --build .
./ntp_lab


Doğrudan g++ ile

g++ -std=c++17 -Iinclude src/*.cpp -o ntp_lab
./ntp_lab


(Tüm dosyalar tek klasördeyse -Iinclude src/*.cpp yerine *.cpp kullanabilirsiniz.)

Geliştiriciler

Akın Özkan – 152120241024

İhsan Kerem Öztürk – 152120251035

Ahmet B. Mollahüseyinoğlu – 152120241106

Mehmet Akif Ağlık – 152120241102

Depo: GitHub - NTP-LabProjesi
