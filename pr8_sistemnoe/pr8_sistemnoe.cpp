// pr8_sistemnoe.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>

const int trass_length = 20;  
volatile int winner = -1;
volatile bool Finish = false;
int turtle_count = 0;

volatile int* positions;

DWORD WINAPI TurtleRun(LPVOID turtleIndex)
{
    int index = (int)(intptr_t)turtleIndex;
    srand(GetCurrentThreadId() + (int)time(NULL));

    while (positions[index] < trass_length && !Finish)
    {
        int step = rand() % 3;  
        positions[index] += step;
        Sleep(rand() % 1000 + 500);  

        if (positions[index] >= trass_length && !Finish)
        {
            Finish = true;
            winner = index;
        }
    }
    return 0;
}

void Visual()
{
    system("cls");
    

    for (int t = 0; t < turtle_count; t++)
    {
        std::cout << "Черепаха " << t+1 << ": [";

        for (int pos = 0; pos < trass_length; pos++)
        {
            if (pos == positions[t])
            {
                std::cout << "*";  
            }
            else if (pos == trass_length - 1)
            {
                std::cout << "|";  
            }
            else
            {
                std::cout << ".";
            }
        }

        std::cout << "]";

       

        std::cout << std::endl;
    }

  
}

int main()
{
    setlocale(0, "rus");
    std::cout << "Введите количество черепах: ";
    std::cin >> turtle_count;

    positions = new int[turtle_count];
    for (int i = 0; i < turtle_count; i++)
    {
        positions[i] = 0;
    }

    HANDLE* turtleThreads = new HANDLE[turtle_count];
    DWORD* threadIDs = new DWORD[turtle_count];

   
    for (int i = 0; i < turtle_count; i++)
    {
        turtleThreads[i] = CreateThread(NULL, 0, TurtleRun, (void*)i, 0, &threadIDs[i]);
        if (turtleThreads[i] == NULL)
        {
            return GetLastError();
        }
    }

    
    while (!Finish)
    {
        Visual();
        Sleep(300); 
    }

   
    Visual();

   
    WaitForMultipleObjects(turtle_count, turtleThreads, TRUE, INFINITE);

   
    for (int i = 0; i < turtle_count; i++)
    {
        CloseHandle(turtleThreads[i]);
    }

    std::cout << std::endl << "Гонка завершена! Победила черепаха номер " << winner+1 << std::endl;

    delete[] positions;
    delete[] turtleThreads;
    delete[] threadIDs;

    return 0;
}