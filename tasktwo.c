#define _CRT_SECURE_NO_WARNINGS
#define N 4

/*Libraries*/
#include <stdio.h>

/*
    Assigned by:
        Student1_Full_Name #ID שיר ברדה 213177843
        Student2_Full_Name #ID רפאל לוי 215279100
*/

/* Function declarations */

void Ex1();
void Ex2();
void Ex3();
void Ex4();

/* Declarations of other sub-functions */

int equalArrays(int[], int[], int, int);
int equalArraysSameSize(int[], int[], int);

void SelectionSort(int[], int);
void swap(int *, int *);
void maxItem(int[], int, int *);

int sortRemoveDup(int[], int);

void printArr(int[], int);

char findFirstVowel(char *);

/* ------------------------------- */

int main()
{
    int select = 0, i, all_Ex_in_loop = 0;
    printf("Run menu once or cyclically?\n(Once - enter 0, cyclically - enter other number) ");
    if (scanf("%d", &all_Ex_in_loop) == 1)
        do
        {
            for (i = 1; i <= N; i++)
                printf("Ex%d--->%d\n", i, i);
            printf("EXIT-->0\n");
            do
            {
                select = 0;
                printf("please select 0-%d : ", N);
                scanf("%d", &select);
            } while ((select < 0) || (select > N));
            switch (select)
            {
            case 1:
                Ex1();
                break;
            case 2:
                Ex2();
                break;
            case 3:
                Ex3();
                break;
            case 4:
                Ex4();
                break;
            }
        } while (all_Ex_in_loop && select);
    return 0;
}

/* Function definitions */

void Ex1()
{
    int A[] = {1, 2, 5, 3}, B[] = {1, 2, 3, 5}, // Initialize the arrays
        sizeA = sizeof(A) / sizeof(int), sizeB = sizeof(B) / sizeof(int);
    printf("\n%s\n\n", equalArrays(A, B, sizeA, sizeB) ? "Arrays are equal" : "Arrays are not equal");
}

void Ex2()
{
    int ar[] = {56, 32, 5, 90, 40, 42, 19}, // Initialize the array
        size = sizeof(ar) / sizeof(int);
    SelectionSort(ar, size);
    printf("\nSorted array:\n");
    printArr(ar, size);
    printf("\n");
}

void Ex3()
{
    int ar[] = {56, 32, 56, 90, 56, 32, 19, 56, 31, 32}, // Initialize the array
        size = sizeof(ar) / sizeof(int), new_size = 0;
    SelectionSort(ar, size); // Sort the source array
    printf("\nArray with duplications:\n");
    printArr(ar, size);
    new_size = sortRemoveDup(ar, size);
    printf("\nArray without duplications:\n");
    printArr(ar, new_size);
    printf("\n");
}

void Ex4()
{
    char str[] = "Her name is Ann", // Initialize the string
        firstVowel;
    firstVowel = findFirstVowel(str);
    if (firstVowel)
        printf("\nThe first vowel is %c\n", firstVowel);
    else
        printf("\nNo vowels in the string\n");
}

/* Sub-Function definitions */

int equalArrays(int A[], int B[], int sizeA, int sizeB)
{
    if (sizeA != sizeB) //(לחסוך עוד קוד) בדיקה מוקדמת: אם הגדלים שונים, המערכים בהכרח לא זהים
        return 0;
    return equalArraysSameSize(A, B, sizeA); // קריאה לפונקציה הרקורסיבית כשהגדלים שווים
}

int equalArraysSameSize(int A[], int B[], int size)
{
    if (size <= 0) // תנאי עצירה: סימנתי לסרוק את כל האיברים ללא הבדלים
        return 1;
    if (A[size - 1] != B[size - 1]) // השוואת האיבר האחרון בשני המערכים; אם שונים - החזר 0 מיד
        return 0;
    return equalArraysSameSize(A, B, size - 1); // קריאה רקורסיבית להשוואת יתר המערך (הקטנת הגודל ב-1)
}

/* שאלה 2: מיון בחירה מהסוף להתחלה  */
void SelectionSort(int ar[], int n)
{
    int max_idx; 
    for (int current_size = n; current_size > 1; current_size--) // הקטנת תת-המערך הנבדק בכל איטרציה
    {
        maxItem(ar, current_size, &max_idx); // מציאת אינדקס האיבר המקסימלי בתת-המערך הנוכחי
        if (max_idx != current_size - 1) // החלפה יעילה: מחליפים רק אם המקסימום לא כבר במקום האחרון
            swap(&ar[max_idx], &ar[current_size - 1]); // החלפת המקסימום עם האיבר האחרון בתת-המערך
    }
}

void swap(int *x, int *y)
{
    int temp = *x; // שמירת הערך המוצבע על ידי x במשתנה עזר
    *x = *y;       
    *y = temp;     
}

void maxItem(int ar[], int size, int *p_max)
{
    *p_max = 0; // אתחול אינדקס המקסימום לאיבר הראשון במערך
    for (int i = 1; i < size; i++) //אז פשוט דואג מי יהיה ראשון 
    {
        if (ar[i] > ar[*p_max]) 
            *p_max = i; 
    }
}

/* שאלה 3: הסרת כפילויות ממערך ממוין  */
int sortRemoveDup(int ar[], int n)
{
    if (n <= 0) 
        return 0;

    int write_idx = 1; 
    for (int read_idx = 1; read_idx < n; read_idx++) 
    {
        if (ar[read_idx] != ar[write_idx - 1]) // בדיקה האם האיבר הנוכחי שונה מהאיבר הייחודי האחרון שנשמר
        {
            ar[write_idx] = ar[read_idx]; // העתקת האיבר הייחודי קדימה למקום הפנוי הבא
            write_idx++; // קידום אינדקס הכתיבה  
        }
    }
    return write_idx; //יתר  
}
//!
/* פונקציית עזר להדפסת מערך */
void printArr(int ar[], int size)
{
    for (int i = 0; i < size; i++) 
        printf("%d ", ar[i]); // הדפסת האיבר הנוכחי עם רווח להפרדה ברורה
    printf("\n"); 
}


char findFirstVowel(char *str)
{
    while (*str != '\0') // סריקת המחרוזת תו אחר תו באמצעות מצביע עד תו הסיום
    {
        switch (*str) // בדיקה ישירה ומהירה אם התו הנוכחי 
        {
        case 'a': case 'A':
        case 'e': case 'E':
        case 'i': case 'I':
        case 'o': case 'O':
        case 'u': case 'U':
            return *str; // החזרה מיידית של התנועה הראשונה שנמצאה (עוצר את הסריקה מוקדם אם הוא מצא)
        }
        str++; 
    }
    return '\0'; 
}

/* ------------------- */