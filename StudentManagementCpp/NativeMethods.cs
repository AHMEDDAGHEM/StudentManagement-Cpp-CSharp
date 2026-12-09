using System.Runtime.InteropServices;     // P/Invoke

namespace StudentManagementUI
{
    // واجهة الربط مع DLL C++
    internal static class NativeMethods
    {
        // مسار DLL يجب أن يكون متاحاً في مجلد التشغيل
        private const string DllName = "StudentCore.dll"; // اسم الـ DLL

        [DllImport(DllName, CallingConvention = CallingConvention.StdCall)]
        public static extern void InitStudentSystem();    // تهيئة النظام

        [DllImport(DllName, CallingConvention = CallingConvention.StdCall,
            CharSet = CharSet.Ansi)]
        public static extern void AddStudent(
            int id,
            string name,
            string major,
            double gpa
        );

        [DllImport(DllName, CallingConvention = CallingConvention.StdCall,
            CharSet = CharSet.Ansi)]
        public static extern int UpdateStudent(
            int id,
            string name,
            string major,
            double gpa
        );

        [DllImport(DllName, CallingConvention = CallingConvention.StdCall)]
        public static extern int DeleteStudent(int id);

        [DllImport(DllName, CallingConvention = CallingConvention.StdCall)]
        public static extern int ExistsStudent(int id);
    }
}
