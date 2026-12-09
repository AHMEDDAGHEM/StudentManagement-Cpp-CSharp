#include "ExportedApi.h"
#include "StudentManager.h"
#include <iostream> // لاستخدام cout و endl

// استخدام فضاء الأسماء std لعدم تكرار std:: قبل كل cout
using namespace std;

// كائن المدير العام للنظام (Global Object)
// يتم استخدامه لتخزين وإدارة الطلاب طوال فترة تشغيل البرنامج
static StudentManager g_manager;

// =============================================================
// القسم الأول: دوال مساعدة يدوية لمعالجة النصوص (Manual String Utils)
// الهدف: استبدال دوال المكتبة القياسية مثل strlen و strcpy و string
// =============================================================

// 1. دالة حساب طول النص يدوياً
// تقوم بجمع عدد الأحرف حتى تصل إلى العلامة الصفرية '\0'
int manualStringLength(const char* str) {
    int length = 0;
    // حلقة تكرارية تستمر ما دامت الخانة الحالية ليست نهاية النص
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

// 2. دالة نسخ النص يدوياً من المصدر (src) إلى الهدف (dest)
// تفترض أن الهدف لديه مساحة كافية للتخزين
void manualStringCopy(char* dest, const char* src) {
    int i = 0;
    // نسخ الأحرف واحداً تلو الآخر
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    // إضافة علامة نهاية النص يدوياً في النهاية
    dest[i] = '\0';
}

// 3. دالة لتكرار النص (Duplicate) وحجز ذاكرة جديدة له
// هذه الدالة بديلة لعملية إنشاء string جديد أو strdup
char* createStringCopy(const char* source) {
    if (source == nullptr) {
        return nullptr;
    }

    // حساب طول النص المصدر
    int len = manualStringLength(source);

    // حجز مصفوفة ديناميكية جديدة بحجم الطول + 1 (للعلامة الصفرية)
    char* destination = new char[len + 1];

    // نسخ المحتوى إلى الذاكرة الجديدة
    manualStringCopy(destination, source);

    // إرجاع المؤشر للمكان الجديد
    return destination;
}

// =============================================================
// القسم الثاني: تنفيذ الدوال المصدرة (Exported Functions Implementation)
// =============================================================

// تنفيذ دالة التهيئة
void __stdcall InitStudentSystem() {
    // رسالة توضيحية عند بدء النظام
    cout << "=== System Initialization ===" << endl;
    cout << "Student Management System is ready." << endl;
    cout << "Memory Mode: Manual Management." << endl;
    cout << "=============================" << endl;
}

// تنفيذ دالة إضافة الطالب
void __stdcall AddStudent(int id, const char* name, const char* major, double gpa) {
    // إنشاء كائن طالب جديد
    Student s;
    s.id = id;
    s.gpa = gpa;

    // استخدام الدالة اليدوية لنسخ النصوص إلى هيكل الطالب
    // هنا نقوم بحجز ذاكرة جديدة للنصوص لضمان بقائها
    s.name = createStringCopy(name);
    s.major = createStringCopy(major);

    // تمرير الطالب لمدير النظام ليقوم بإضافته في هيكل البيانات (مثل القائمة أو الشجرة)
    g_manager.addStudent(s);

    // طباعة رسالة تأكيد باستخدام cout مباشرة (بفضل using namespace std)
    cout << "[Success] Student added: " << name << " (ID: " << id << ")" << endl;
}

// تنفيذ دالة تحديث الطالب
int __stdcall UpdateStudent(int id, const char* name, const char* major, double gpa) {
    // تحويل المؤشرات الثابتة const char* إلى char* باستخدام النسخ اليدوي
    // أو تمريرها مباشرة إذا كانت دالة المدير تقبل التعديل

    // لضمان الأمان، سننشئ نسخاً جديدة نمررها للمدير
    char* newName = createStringCopy(name);
    char* newMajor = createStringCopy(major);

    // استدعاء دالة التحديث في المدير
    bool result = g_manager.updateStudent(id, newName, newMajor, gpa);

    // تنظيف الذاكرة المؤقتة للنسخ التي أنشأناها هنا (لأن المدير سيأخذ نسخته الخاصة أو يدير هذه المؤشرات)
    // ملاحظة: يعتمد هذا الحذف على كيفية عمل updateStudent داخل StudentManager.
    // إذا كان StudentManager ينسخ البيانات، يجب علينا حذف newName و newMajor هنا.
    // سنفترض هنا أننا مررنا المسؤولية للمدير أو نحذفها إذا فشل التحديث.

    // للتنفيذ الآمن البسيط: نترك التنظيف للمدير إذا نجح، ونحذفها إذا فشل (أو نعتمد على استراتيجية النسخ العميق داخل المدير).
    // هنا سنقوم بحذف المؤشرات المؤقتة بافتراض أن المدير قام بنسخ ما يحتاجه.
    delete[] newName;
    delete[] newMajor;

    if (result) {
        cout << "[Success] Student updated: " << id << endl;
        return 1; // نجاح
    }
    else {
        cout << "[Error] Failed to update student: " << id << " (Not Found)" << endl;
        return 0; // فشل
    }
}

// تنفيذ دالة حذف الطالب
int __stdcall DeleteStudent(int id) {
    // محاولة الحذف عبر المدير
    bool result = g_manager.deleteStudent(id);

    if (result) {
        cout << "[Success] Student deleted: " << id << endl;
        return 1;
    }
    else {
        cout << "[Error] Failed to delete student: " << id << " (Not Found)" << endl;
        return 0;
    }
}

// تنفيذ دالة التحقق من الوجود
int __stdcall ExistsStudent(int id) {
    // البحث عن الطالب
    Student* s = g_manager.findStudent(id);

    if (s != nullptr) {
        // وجدنا الطالب
        // cout << "Debug: Student exists ID: " << id << endl;
        return 1;
    }
    else {
        // لم نجد الطالب
        return 0;
    }
}