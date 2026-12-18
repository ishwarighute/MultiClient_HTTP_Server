#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>



#define PORT 8080
#define BUFFER_SIZE 8192
#define MAX_CLIENTS FD_SETSIZE

volatile LONG running = 1;

SOCKET clients[MAX_CLIENTS];

BOOL WINAPI consoleHandler(DWORD signal)
{
    if (signal == CTRL_C_EVENT ||
        signal == CTRL_CLOSE_EVENT ||
        signal == CTRL_BREAK_EVENT)
    {
        InterlockedExchange(&running, 0);
        return TRUE;
    }

    return FALSE;
}

/*
 * Function: getMimeType
 * Purpose: Determines the MIME type based on the file extension.
 * Parameter: filename - Name of the requested file.
 * Returns: MIME type string or application/octet-stream
 *          if the extension is not supported.
 */
const char *getMimeType(const char *filename)
{
    const char *ext = strrchr(filename, '.');

    if (!ext)
        return "application/octet-stream";

    if (_stricmp(ext, ".html") == 0 ||
        _stricmp(ext, ".htm") == 0)
        return "text/html";

    if (_stricmp(ext, ".css") == 0)
        return "text/css";

    if (_stricmp(ext, ".js") == 0)
        return "application/javascript";

    if (_stricmp(ext, ".jpg") == 0 ||
        _stricmp(ext, ".jpeg") == 0)
        return "image/jpeg";

    if (_stricmp(ext, ".png") == 0)
        return "image/png";

    if (_stricmp(ext, ".gif") == 0)
        return "image/gif";

    if (_stricmp(ext, ".txt") == 0)
        return "text/plain";

    if (_stricmp(ext, ".pdf") == 0)
        return "application/pdf";

    if (_stricmp(ext, ".json") == 0)
        return "application/json";

    return "application/octet-stream";
}
/*
 * Function: sendAll
 * Purpose: Sends all data to the connected client.
 * Parameters:
 *   client - Client socket.
 *   data   - Data to be transmitted.
 *   length - Total number of bytes to send.
 * Returns: 1 if all data is sent successfully, otherwise 0.
 */
int sendAll(SOCKET client, const char *data, int length)
{
    int total = 0;

    while (total < length)
    {
        int sent = send(client, data + total,
                        length - total, 0);

        if (sent == SOCKET_ERROR || sent == 0)
            return 0;

        total += sent;
    }

    return 1;
}

void sendError(SOCKET client, int status,
               const char *message)
{
    char body[512];
    char header[1024];

    int bodyLength = snprintf(
        body, sizeof(body),
        "<html><body><h1>%d %s</h1></body></html>",
        status, message
    );

    int headerLength = snprintf(
        header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n\r\n",
        status, message, bodyLength
    );

    sendAll(client, header, headerLength);
    sendAll(client, body, bodyLength);
}

/*
 * Function: isSafePath
 * Purpose: Prevents directory traversal and unsafe URL paths.
 * Parameter: path - Requested URL path.
 * Returns: 1 if the path is safe, otherwise 0.
 */
int isSafePath(const char *path)
{
    if (path == NULL || path[0] != '/')
        return 0;

    if (strstr(path, "..") != NULL)
        return 0;

    if (strchr(path, ':') != NULL)
        return 0;

    /* Reject URL-encoded characters to prevent encoded traversal. */
    if (strchr(path, '%') != NULL)
        return 0;

    /* Reject Windows-style directory separators. */
    if (strchr(path, '\\') != NULL)
        return 0;

    return 1;
}

/*
 * Function: serveFile
 * Purpose: Finds and serves the requested file from the www directory.
 * Parameters:
 *   client   - Client socket.
 *   path     - Requested file path.
 *   headOnly - If 1, sends only HTTP headers; if 0, sends the file.
 * Returns: void. Sends the HTTP response directly to the client.
 */
void serveFile(SOCKET client, const char *path, int headOnly)
{
    char filename[1024];
    char header[1024];

    if (!isSafePath(path))
    {
        sendError(client, 403, "Forbidden");
        return;
    }

    if (strcmp(path, "/") == 0)
        path = "/index.html";

    snprintf(filename, sizeof(filename), "www%s", path);

    for (int i = 0; filename[i] != '\0'; i++)
    {
        if (filename[i] == '/')
            filename[i] = '\\';
    }

    FILE *file = fopen(filename, "rb");

    if (!file)
    {
        sendError(client, 404, "Not Found");
        return;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    if (fileSize < 0)
    {
        fclose(file);
        sendError(client, 500, "Internal Server Error");
        return;
    }

    const char *mime = getMimeType(filename);

    int headerLength = snprintf(
        header, sizeof(header),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %ld\r\n"
        "Connection: close\r\n\r\n",
        mime, fileSize
    );

    if (!sendAll(client, header, headerLength))
    {
        fclose(file);
        return;
    }

    if (!headOnly)
    {
        char buffer[BUFFER_SIZE];
        size_t bytesRead;

        while ((bytesRead = fread(buffer, 1,
                                  sizeof(buffer), file)) > 0)
        {
            if (!sendAll(client, buffer, (int)bytesRead))
                break;
        }
    }

    fclose(file);
}

void handleRequest(SOCKET client)
{
    char buffer[BUFFER_SIZE + 1];

    int received = recv(client, buffer, BUFFER_SIZE, 0);

    if (received <= 0)
        return;

    buffer[received] = '\0';

    char method[16];
    char path[1024];
    char version[32];

    if (sscanf(buffer, "%15s %1023s %31s",
               method, path, version) != 3)
    {
        sendError(client, 400, "Bad Request");
        return;
    }

    if (strcmp(method, "GET") != 0 &&
        strcmp(method, "HEAD") != 0)
    {
        sendError(client, 405, "Method Not Allowed");
        return;
    }

    if (strncmp(version, "HTTP/", 5) != 0 ||
        path[0] != '/')
    {
        sendError(client, 400, "Bad Request");
        return;
    }

    char *query = strchr(path, '?');

    if (query)
        *query = '\0';

    serveFile(client, path, strcmp(method, "HEAD") == 0);
}

int main(int argc, char *argv[])
{
    WSADATA wsaData;
    SOCKET serverSocket;
    struct sockaddr_in serverAddress;

    int port = PORT;
 if (argc > 2)
{
    printf("Usage: server.exe [port]\n");
    return 1;
}

if (argc == 2)
{
    char *end;
    long portValue = strtol(argv[1], &end, 10);

    if (argv[1][0] == '\0' || *end != '\0' ||
        portValue < 1 || portValue > 65535)
    {
        printf("Invalid port number. Use a port between 1 and 65535.\n");
        return 1;
    }

    port = (int)portValue;
}

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        printf("Winsock initialization failed.\n");
        return 1;
    }

    SetConsoleCtrlHandler(consoleHandler, TRUE);

    serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (serverSocket == INVALID_SOCKET)
    {
        printf("Socket creation failed.\n");
        WSACleanup();
        return 1;
    }

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons((u_short)port);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket,
             (struct sockaddr *)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR)
    {
        printf("Bind failed. Error: %d\n", WSAGetLastError());
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR)
    {
        printf("Listen failed.\n");
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    for (int i = 0; i < MAX_CLIENTS; i++)
        clients[i] = INVALID_SOCKET;

    printf("\n====================================\n");
    printf("    MULTI-CLIENT HTTP WEB SERVER\n");
    printf("====================================\n");
    printf("Server running at http://localhost:%d\n", port);
    printf("Press CTRL+C to stop the server.\n\n");

    while (InterlockedCompareExchange(&running, 1, 1))
    {
        fd_set readfds;
        FD_ZERO(&readfds);

        FD_SET(serverSocket, &readfds);

        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            if (clients[i] != INVALID_SOCKET)
                FD_SET(clients[i], &readfds);
        }

        struct timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        int activity = select(0, &readfds, NULL, NULL, &timeout);

        if (activity == SOCKET_ERROR)
        {
            printf("Select error: %d\n", WSAGetLastError());
            break;
        }

        if (FD_ISSET(serverSocket, &readfds))
        {
            SOCKET newClient = accept(serverSocket, NULL, NULL);

            if (newClient != INVALID_SOCKET)
            {
                int added = 0;

                for (int i = 0; i < MAX_CLIENTS; i++)
                {
                    if (clients[i] == INVALID_SOCKET)
                    {
                        clients[i] = newClient;
                        added = 1;
                        printf("New client connected.\n");
                        break;
                    }
                }

                if (!added)
                {
                    sendError(newClient, 503,
                              "Service Unavailable");
                    closesocket(newClient);
                }
            }
        }

        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            if (clients[i] != INVALID_SOCKET &&
                FD_ISSET(clients[i], &readfds))
            {
                SOCKET client = clients[i];

                handleRequest(client);

                closesocket(client);
                clients[i] = INVALID_SOCKET;

                printf("Client request completed.\n");
            }
        }
    }

    printf("\nShutting down server...\n");

    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (clients[i] != INVALID_SOCKET)
            closesocket(clients[i]);
    }

    closesocket(serverSocket);
    WSACleanup();

    printf("Server stopped successfully.\n");

    return 0;
}