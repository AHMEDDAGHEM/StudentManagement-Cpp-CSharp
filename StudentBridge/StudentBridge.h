#pragma once

// ≈⁄·«‰ ›ﬁÿ ⁄‰ StudentManager ﬂ‹ native
class StudentManager;

namespace StudentBridge {

    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Runtime::InteropServices;

    public ref class Bridge {
    private:
        StudentManager* _manager;

        char* ToChars(String^ str);
        void FreeChars(char* ptr);

    public:
        Bridge();
        ~Bridge();
        !Bridge();

        // ≈œ«—… «·ÿ·«»
        void AddStudent(int id, String^ name, String^ major, double gpa);
        bool UpdateStudent(int id, String^ name, String^ major, double gpa);
        bool DeleteStudent(int id);
        bool UndoLastAction();

        // ⁄—÷ Ê»ÕÀ
        List<String^>^ GetAllStudents();
        int SequentialSearch(int id);
        int BinarySearch(int id);

        // ›—“
        List<String^>^ SortStudents(bool byId);

        // ÿ«»Ê—
        void EnqueueStudent(int id, String^ reason);
        bool DequeueStudent([Out] int% id, [Out] String^% reason);
        List<String^>^ GetQueueSnapshot();

        // Ã—«›
        void AddPrerequisite(String^ course, String^ prereq);
        List<String^>^ GetPrerequisites(String^ course);

        // ”Ã·
        List<String^>^ GetHistory();
    };
}
