using System;
using System.Collections.Generic;
using System.Linq;
using System.Windows;
using System.Windows.Media;
using StudentBridge;

namespace StudentManagementUI
{
    public class StudentView
    {
        public int Id { get; set; }
        public string Name { get; set; }
        public string Major { get; set; }
        public double Gpa { get; set; }
        // خاصية جديدة للعرض فقط (الاندكس)
        public string SearchIndex { get; set; } = "-";
    }

    public partial class MainWindow : Window
    {
        private readonly Bridge _bridge = new Bridge();

        public MainWindow()
        {
            InitializeComponent();
            LoadStudentsToGrid();
            SetStatus("تم الاتصال بنجاح");
        }

        // ... [نفس الدوال السابقة للتنقل والحقول ...]

        private void SetStatus(string msg, bool isSuccess = true)
        {
            txtStatus.Text = $"{DateTime.Now:HH:mm:ss} | {msg}";
            txtStatus.Foreground = isSuccess ? Brushes.LightGray : Brushes.OrangeRed;
        }

        private void Nav_Students_Click(object sender, RoutedEventArgs e) { MainTabs.SelectedIndex = 0; PageTitle.Text = "إدارة الطلاب"; }
        private void Nav_Search_Click(object sender, RoutedEventArgs e) { MainTabs.SelectedIndex = 1; PageTitle.Text = "البحث والفرز"; }
        private void Nav_Queue_Click(object sender, RoutedEventArgs e) { MainTabs.SelectedIndex = 2; PageTitle.Text = "طابور الانتظار"; }
        private void Nav_Graph_Click(object sender, RoutedEventArgs e) { MainTabs.SelectedIndex = 3; PageTitle.Text = "المواد والسجل"; }

        // --- التحديث المهم: البحث وإظهار الإندكس ---
        private void Seq_Click(object sender, RoutedEventArgs e)
        {
            if (int.TryParse(txtSearchId.Text, out int id))
            {
                int idx = _bridge.SequentialSearch(id);
                ShowResult(idx);
            }
        }

        private void Bin_Click(object sender, RoutedEventArgs e)
        {
            if (int.TryParse(txtSearchId.Text, out int id))
            {
                int idx = _bridge.BinarySearch(id);
                ShowResult(idx);
            }
        }

        private void ShowResult(int idx)
        {
            if (idx != -1)
            {
                var all = ParseStudents(_bridge.GetAllStudents());
                if (idx < all.Count)
                {
                    var student = all[idx];
                    // تعيين الإندكس ليظهر في الجدول
                    student.SearchIndex = idx.ToString();

                    dgSearchResults.ItemsSource = new List<StudentView> { student };
                    SetStatus($"تم العثور على الطالب في الموقع (Index): {idx}", true);
                }
            }
            else
            {
                dgSearchResults.ItemsSource = null;
                SetStatus("الطالب غير موجود", false);
                MessageBox.Show("الطالب غير موجود");
            }
        }

        // --- باقي الدوال (نفس السابق) ---
        private List<StudentView> ParseStudents(List<string> raw)
        {
            var list = new List<StudentView>();
            if (raw == null) return list;
            foreach (var line in raw)
            {
                var parts = line.Split('|');
                if (parts.Length < 4) continue;
                if (int.TryParse(parts[0], out int id) && double.TryParse(parts[3], out double gpa))
                    list.Add(new StudentView { Id = id, Name = parts[1], Major = parts[2], Gpa = gpa });
            }
            return list;
        }

        private void LoadStudentsToGrid()
        {
            var raw = _bridge.GetAllStudents();
            dgStudents.ItemsSource = ParseStudents(raw);
        }

        private void ClearForm_Click(object sender, RoutedEventArgs e) { txtId.Text = ""; txtName.Text = ""; txtMajor.Text = ""; txtGpa.Text = ""; }

        private void Add_Click(object sender, RoutedEventArgs e)
        {
            if (int.TryParse(txtId.Text, out int id) && double.TryParse(txtGpa.Text, out double gpa))
            {
                try
                {
                    _bridge.AddStudent(id, txtName.Text, txtMajor.Text, gpa);
                    LoadStudentsToGrid();
                    SetStatus("تم الإضافة");
                    ClearForm_Click(null, null);
                }
                catch (Exception ex) { SetStatus(ex.Message, false); MessageBox.Show(ex.Message); }
            }
        }

        private void Update_Click(object sender, RoutedEventArgs e)
        {
            if (int.TryParse(txtId.Text, out int id) && double.TryParse(txtGpa.Text, out double gpa))
            {
                if (_bridge.UpdateStudent(id, txtName.Text, txtMajor.Text, gpa)) { LoadStudentsToGrid(); SetStatus("تم التعديل"); }
                else SetStatus("غير موجود", false);
            }
        }

        private void Delete_Click(object sender, RoutedEventArgs e)
        {
            if (int.TryParse(txtId.Text, out int id))
            {
                if (_bridge.DeleteStudent(id)) { LoadStudentsToGrid(); SetStatus("تم الحذف"); }
                else SetStatus("غير موجود", false);
            }
        }

        private void Undo_Click(object sender, RoutedEventArgs e)
        {
            if (_bridge.UndoLastAction()) { LoadStudentsToGrid(); SetStatus("تم التراجع"); }
            else SetStatus("لا يوجد تراجع", false);
        }

        private void SeedData_Click(object sender, RoutedEventArgs e)
        {
            try
            {
                // قائمة بـ 10 طلاب (الأرقام تبدأ من 1)
                var students = new[]
                {
                    new { Id = 1, Name = "أحمد محمد علي", Major = "علوم حاسوب", Gpa = 95.5 },
                    new { Id = 2, Name = "سارة عبدالله", Major = "نظم معلومات", Gpa = 88.0 },
                    new { Id = 3, Name = "عمر خالد", Major = "هندسة برمجيات", Gpa = 92.4 },
                    new { Id = 4, Name = "ليلى يوسف", Major = "أمن سيبراني", Gpa = 85.0 },
                    new { Id = 5, Name = "محمد جمال", Major = "ذكاء اصطناعي", Gpa = 98.2 },
                    new { Id = 6, Name = "نورة سالم", Major = "تقنية معلومات", Gpa = 79.5 },
                    new { Id = 7, Name = "فهد ناصر", Major = "شبكات", Gpa = 84.0 },
                    new { Id = 8, Name = "ريم حمد", Major = "علوم بيانات", Gpa = 91.8 },
                    new { Id = 9, Name = "ياسر وليد", Major = "هندسة حاسوب", Gpa = 76.5 },
                    new { Id = 10, Name = "مها صالح", Major = "تطوير ويب", Gpa = 90.0 }
                };

                int count = 0;
                foreach (var s in students)
                {
                    try
                    {
                        // إضافة الطالب
                        _bridge.AddStudent(s.Id, s.Name, s.Major, s.Gpa);
                        count++;
                    }
                    catch
                    {
                        // تجاهل إذا كان الرقم (1, 2...) موجوداً مسبقاً
                    }
                }

                LoadStudentsToGrid();

                if (count > 0)
                    SetStatus($"تم إضافة {count} طلاب (IDs: 1-10)");
                else
                    SetStatus("البيانات موجودة بالفعل", false);
            }
            catch (Exception ex)
            {
                SetStatus("خطأ: " + ex.Message, false);
            }
        }

        private void SortById_Click(object sender, RoutedEventArgs e)
        {
            dgSearchResults.ItemsSource = ParseStudents(_bridge.SortStudents(true));
            SetStatus("تم الفرز (ID)");
        }

        private void SortByGpa_Click(object sender, RoutedEventArgs e)
        {
            dgSearchResults.ItemsSource = ParseStudents(_bridge.SortStudents(false));
            SetStatus("تم الفرز (GPA)");
        }

        private void Enqueue_Click(object sender, RoutedEventArgs e)
        {
            if (int.TryParse(txtQueueId.Text, out int id)) { _bridge.EnqueueStudent(id, txtQueueReason.Text); ShowQueue_Click(null, null); txtQueueId.Text = ""; }
        }

        private void ProcessQueue_Click(object sender, RoutedEventArgs e)
        {
            if (_bridge.DequeueStudent(out int id, out string r)) { ShowQueue_Click(null, null); MessageBox.Show($"تمت المعالجة: {id}"); }
        }

        private void ShowQueue_Click(object sender, RoutedEventArgs e)
        {
            var raw = _bridge.GetQueueSnapshot();
            lbQueue.ItemsSource = raw;
            txtNextInQueue.Text = raw.Count > 0 ? "التالي: " + raw[0] : "---";
        }

        private void AddPrereq_Click(object sender, RoutedEventArgs e) { _bridge.AddPrerequisite(txtCourse.Text, txtPrereq.Text); SetStatus("تم الربط"); }
        private void ShowPrereq_Click(object sender, RoutedEventArgs e) { lbPrereqs.ItemsSource = _bridge.GetPrerequisites(txtCourse.Text); }
        private void History_Click(object sender, RoutedEventArgs e) { lbHistory.ItemsSource = _bridge.GetHistory(); }

        private void MainTabs_SelectionChanged(object sender, System.Windows.Controls.SelectionChangedEventArgs e)
        {

        }

        private void TextBox_TextChanged(object sender, System.Windows.Controls.TextChangedEventArgs e)
        {

        }

        private void MainTabs_SelectionChanged_1(object sender, System.Windows.Controls.SelectionChangedEventArgs e)
        {

        }
    }
}