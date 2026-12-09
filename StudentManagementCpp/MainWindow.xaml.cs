using System;
using System.Globalization;
using System.Windows;

namespace StudentManagementUI
{
    public partial class MainWindow : Window
    {
        public MainWindow()
        {
            InitializeComponent();              // تهيئة عناصر الواجهة
            NativeMethods.InitStudentSystem();  // استدعاء تهيئة النظام من DLL
        }

        // تعامل مع زر إضافة طالب
        private void BtnAdd_Click(object sender, RoutedEventArgs e)
        {
            try
            {
                int id = int.Parse(TxtId.Text);                         // قراءة ID
                string name = TxtName.Text;                             // قراءة الاسم
                string major = TxtMajor.Text;                           // قراءة التخصص
                double gpa = double.Parse(TxtGpa.Text,
                    CultureInfo.InvariantCulture);                      // قراءة المعدل

                NativeMethods.AddStudent(id, name, major, gpa);         // استدعاء DLL

                MessageBox.Show("Student added via C++ DLL.");          // إشعار بسيط
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);                // معالجة خطأ الإدخال
            }
        }

        // تعامل مع زر تحديث طالب
        private void BtnUpdate_Click(object sender, RoutedEventArgs e)
        {
            try
            {
                int id = int.Parse(TxtId.Text);
                string name = TxtName.Text;
                string major = TxtMajor.Text;
                double gpa = double.Parse(TxtGpa.Text,
                    CultureInfo.InvariantCulture);

                int ok = NativeMethods.UpdateStudent(id, name, major, gpa);
                if (ok == 1)
                    MessageBox.Show("Student updated.");
                else
                    MessageBox.Show("Student not found.");
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        // تعامل مع زر حذف طالب
        private void BtnDelete_Click(object sender, RoutedEventArgs e)
        {
            try
            {
                int id = int.Parse(TxtId.Text);
                int ok = NativeMethods.DeleteStudent(id);
                if (ok == 1)
                    MessageBox.Show("Student deleted.");
                else
                    MessageBox.Show("Student not found.");
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        // تعامل مع زر Exists?
        private void BtnExists_Click(object sender, RoutedEventArgs e)
        {
            try
            {
                int id = int.Parse(TxtId.Text);
                int exists = NativeMethods.ExistsStudent(id);
                if (exists == 1)
                    MessageBox.Show("Student exists.");
                else
                    MessageBox.Show("Student does not exist.");
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }
    }
}
