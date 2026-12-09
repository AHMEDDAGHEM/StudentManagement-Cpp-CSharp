#pragma once

// تعريف ماكرو للتصدير (Export) بناءً على نظام التشغيل
#ifdef _WIN32
#define DLL_EXPORT __declspec(dllexport)
#else
#define DLL_EXPORT
#endif

// استخدام extern "C" لضمان عدم تغيير أسماء الدوال (Name Mangling)
// ولضمان التوافق مع لغات البرمجة الأخرى مثل C# و Python
extern "C" {

    // دالة لتهيئة النظام (إنشاء البيانات الأولية أو الترحيب)
    DLL_EXPORT void __stdcall InitStudentSystem();

    // دالة لإضافة طالب جديد
    // تستقبل النصوص كمؤشرات (const char*) لضمان التوافق
    DLL_EXPORT void __stdcall AddStudent(
        int id,
        const char* name,
        const char* major,
        double gpa
    );

    // دالة لتحديث بيانات طالب موجود
    // ترجع 1 في حالة النجاح، و 0 في حالة الفشل
    DLL_EXPORT int __stdcall UpdateStudent(
        int id,
        const char* name,
        const char* major,
        double gpa
    );

    // دالة لحذف طالب باستخدام الرقم الجامعي
    // ترجع 1 في حالة النجاح، و 0 في حالة الفشل
    DLL_EXPORT int __stdcall DeleteStudent(int id);

    // دالة للتحقق من وجود طالب
    // ترجع 1 إذا كان الطالب موجوداً، و 0 إذا لم يكن موجوداً
    DLL_EXPORT int __stdcall ExistsStudent(int id);
}