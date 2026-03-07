#include <stdio.h>
#include <string.h>
char message[100] = " this is a message to be encrypte";
int keySize = 10;
char key[10] = "1234567890";
int encryptedData[100];
int decryptedData[100];

int decryption(int encryptedData[], int messageLength)
{
    int i, j;

    for (i = 0; i < messageLength; i++)
    {
        decryptedData[i] = (encryptedData[i] - ((int)key[0] - (int)'0') - ((int)key[1] - (int)'0')) / 2;
    }
    for (i = 0; i < messageLength; i++)
    {
        printf("%d ", decryptedData[i]);
    }
}

int encryption(int ascii[], int messageLength)
{
    int i, j;

    for (i = 0; i < messageLength; i++)
    {
        for (j = 0; j < strlen(key); j++)
        {
            encryptedData[i] = encryptedData[i] + ((int)key[j] - (int)'0') + ascii[i];
        }
    }
    for (i = 0; i < messageLength; i++)
    {
        printf("%d ", encryptedData[i]);
    }
    printf("\n");
    decryption(encryptedData, messageLength);
}

int main()
{
    int messageLength = strlen(message);
    char output[100];
    int i = 0;
    int ascii[100];
    while (message[i] != '\0')
    {
        ascii[i] = (int)message[i];
        i++;
    }

    for (i = 0; i < messageLength; i++)
    {
        printf("%d ", ascii[i]);
    }

    printf("\n");
    encryption(ascii, messageLength);
}
