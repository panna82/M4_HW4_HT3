#include <iostream>
#include "Windows.h"

void print_arr(int* arr, int lsize, int fsize)
{
    std::cout << "Динамический массив: ";
    for (int i = 0; i < fsize; i++)
    {
        if (i < lsize) std::cout << arr[i] << " ";
        else std::cout << "_ ";
    }
    if (fsize ==0) std::cout << "_ ";
    std::cout << std::endl;
}
int* changed_arr(int* arr, int* lsize, int* fsize)
{
    if ((*lsize -1) > *fsize*1/3)
    {
        for (int i = 0; i <*lsize; i++) arr[i] = arr[i+1];
        *lsize = *lsize - 1;
        return arr;
    }
    else
    {
        int* new_arr = new int[*fsize/3]{ 0 };
        *fsize = *fsize / 3;
        for (int i = 0; i < *lsize-1; i++) new_arr[i] = arr[i+1];
        *lsize = *lsize - 1;
        delete[] arr;
        return new_arr;
    }
}

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int fsize = 0;
    int lsize = 0;
    
    std::cout << "Введите фактичеcкий размер массива: ";
    std::cin >> fsize;
    std::cout << "Введите логический размер массива: ";
    std::cin >> lsize;
    if (lsize > fsize) std::cout << "Ошибка! Логический размер массива не может превышать фактический!";
    else
    {
        int* arr = new int[fsize];
        for (int i = 0; i < lsize; i++)
        {
            std::cout << "Введите arr[" << i << "]: ";
            std::cin >> arr[i];
        }
        print_arr(arr, lsize, fsize);
        std::cout << "Удалить первый элемент? (1-да; 2-нет)";
        int answ = 0;
        std::cin >> answ;
        while (answ == 1)
        {
            arr = changed_arr(arr, &lsize, &fsize);
            print_arr(arr, lsize, fsize);
            std::cout << "Удалить первый элемент? (1-да; 2-нет)";
            std::cin >> answ;
          
            if (lsize == 0)
            {
                std::cout << "Невозможно удалить первый элемент, так как массив пустой. До свидания!\n";
                answ = 0;
            }
        }
        if (answ == 2) 
        { std::cout << "Спасибо! Ваш динамический массив: "; print_arr(arr, lsize, fsize); }
    }

    return 0;
}
