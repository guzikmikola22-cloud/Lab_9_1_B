#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_9_1_B/Lab_9_1_B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest91B
{
    TEST_CLASS(UnitTest91B)
    {
    public:

        // Тест 1: Перевірка максимального середнього балу з урахуванням об'єднання (union)
        TEST_METHOD(TestMaxAverageGrade_UnionFields)
        {
            Student p[3];
            // Студент 1: Комп'ютерні науки (КН), використовує поле programuvannya.
            // Середній бал = (5 + 5 + 5) / 3 = 5.0
            p[0].spec = KN; p[0].fizyka = 5; p[0].matematyka = 5; p[0].programuvannya = 5;

            // Студент 2: Інформатика (INF), використовує поле chyselni_metody.
            // Середній бал = (3 + 4 + 2) / 3 = 3.0
            p[1].spec = INF; p[1].fizyka = 3; p[1].matematyka = 4; p[1].chyselni_metody = 2;

            // Студент 3: Математика та економіка (ME), використовує поле pedagogika.
            // Середній бал = (4 + 4 + 4) / 3 = 4.0
            p[2].spec = ME; p[2].fizyka = 4; p[2].matematyka = 4; p[2].pedagogika = 4;

            double maxAvg = MaxAverageGrade(p, 3);

            // Очікуємо максимальний бал 5.0
            Assert::AreEqual(5.0, maxAvg, 0.001);
        }

        // Тест 2: Перевірка максимального середнього балу, якщо студент лише один
        TEST_METHOD(TestMaxAverageGrade_SingleStudent)
        {
            Student p[1];
            // Студент: Фізика та інформатика (FI), використовує pedagogika.
            // Середній бал = (4 + 5 + 3) / 3 = 4.0
            p[0].spec = FI; p[0].fizyka = 4; p[0].matematyka = 5; p[0].pedagogika = 3;

            double maxAvg = MaxAverageGrade(p, 1);

            // Очікуємо 4.0 з точністю до 0.001
            Assert::AreEqual(4.0, maxAvg, 0.001);
        }

        // Тест 3: Перевірка відсотка з фізики, якщо є і хороші (5,4), і погані (3) оцінки
        TEST_METHOD(TestPercentPhysics_MixedGrades)
        {
            Student p[3];
            p[0].fizyka = 5; // Підходить
            p[1].fizyka = 4; // Підходить
            p[2].fizyka = 3; // Не підходить

            double percent = PercentPhysicsGoodGrades(p, 3);

            // 2 з 3 студентів мають хороші оцінки -> це 66.666...%
            Assert::AreEqual(66.6666, percent, 0.001);
        }

        // Тест 4: Перевірка відсотка з фізики, якщо ніхто не має хороших оцінок
        TEST_METHOD(TestPercentPhysics_NoGoodGrades)
        {
            Student p[2];
            p[0].fizyka = 3; // Не підходить
            p[1].fizyka = 2; // Не підходить

            double percent = PercentPhysicsGoodGrades(p, 2);

            // 0 з 2 студентів мають хороші оцінки -> це 0.0%
            Assert::AreEqual(0.0, percent, 0.001);
        }
    };
}