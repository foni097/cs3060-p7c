#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Function prototypes
int fcfs(int arr[], int n);
int sstf(int arr[], int n);
int look(int arr[], int n);
int clook(int arr[], int n);

// Helper for absolute value
int abs_val(int x)
{
    return (x < 0) ? -x : x;
}

// Copy array
void copy_array(int src[], int dest[], int n)
{
    for (int i = 0; i < n; i++)
    {
        dest[i] = src[i];
    }
}

// Sort array (bubble sort is fine for n <= 100)
void sort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (arr[i] > arr[j])
            {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int main()
{
    int arr[MAX];
    int n = 0;

    // Read input: first number = initial head, rest = requests
    while (scanf("%d", &arr[n]) != EOF && n < MAX)
    {
        n++;
    }

    if (n < 1)
    {
        printf("No input provided.\n");
        return 0;
    }

    printf("Assignment 7: Block Access Algorithm\n");
    printf("By: Peni Telefoni\n\n");

    printf("FCFS Total Seek: %d\n", fcfs(arr, n));
    printf("SSTF Total Seek: %d\n", sstf(arr, n));
    printf("LOOK Total Seek: %d\n", look(arr, n));
    printf("C-LOOK Total Seek: %d\n", clook(arr, n));

    return 0;
}

//////////////////////////////////////////////////////
// FCFS
//////////////////////////////////////////////////////
int fcfs(int arr[], int n)
{
    int total = 0;
    for (int i = 1; i < n; i++)
    {
        total += abs_val(arr[i] - arr[i - 1]);
    }
    return total;
}

//////////////////////////////////////////////////////
// SSTF
//////////////////////////////////////////////////////
int sstf(int arr[], int n)
{
    int visited[MAX] = {0};
    int total = 0;
    int current = arr[0];

    visited[0] = 1;

    for (int i = 1; i < n; i++)
    {
        int min_dist = 1000000;
        int index = -1;

        for (int j = 1; j < n; j++) // start from 1 because 0 is head
        {
            if (!visited[j])
            {
                int dist = abs_val(current - arr[j]);
                if (dist < min_dist)
                {
                    min_dist = dist;
                    index = j;
                }
            }
        }

        if (index == -1)
            break;

        visited[index] = 1;
        total += min_dist;
        current = arr[index];
    }

    return total;
}

//////////////////////////////////////////////////////
// LOOK (Non-circular) - Fixed
//////////////////////////////////////////////////////
int look(int arr[], int n)
{
    if (n <= 1)
        return 0;

    int temp[MAX];
    copy_array(arr, temp, n);
    int head = temp[0];

    // Separate requests >= head and < head (excluding head itself)
    int right[MAX], left[MAX];
    int r_count = 0, l_count = 0;

    for (int i = 1; i < n; i++)
    {
        if (temp[i] >= head)
            right[r_count++] = temp[i];
        else
            left[l_count++] = temp[i];
    }

    // Sort both sides
    sort(right, r_count);
    sort(left, l_count);

    int total = 0;
    int current = head;

    // 1. Service right (higher tracks) first
    for (int i = 0; i < r_count; i++)
    {
        total += abs_val(current - right[i]);
        current = right[i];
    }

    // 2. Then reverse and service left (lower tracks) from highest to lowest
    for (int i = l_count - 1; i >= 0; i--)
    {
        total += abs_val(current - left[i]);
        current = left[i];
    }

    return total;
}

//////////////////////////////////////////////////////
// C-LOOK - Fixed
//////////////////////////////////////////////////////
int clook(int arr[], int n)
{
    if (n <= 1)
        return 0;

    int temp[MAX];
    copy_array(arr, temp, n);
    int head = temp[0];

    // Separate requests >= head and < head
    int right[MAX], left[MAX];
    int r_count = 0, l_count = 0;

    for (int i = 1; i < n; i++)
    {
        if (temp[i] >= head)
            right[r_count++] = temp[i];
        else
            left[l_count++] = temp[i];
    }

    // Sort both
    sort(right, r_count);
    sort(left, l_count);

    int total = 0;
    int current = head;

    // 1. Service all to the right
    for (int i = 0; i < r_count; i++)
    {
        total += abs_val(current - right[i]);
        current = right[i];
    }

    // 2. If there are requests on the left, jump to the lowest one
    if (l_count > 0)
    {
        total += abs_val(current - left[0]); // big jump
        current = left[0];

        // 3. Continue servicing left side from low to high
        for (int i = 1; i < l_count; i++)
        {
            total += abs_val(current - left[i]);
            current = left[i];
        }
    }

    return total;
}