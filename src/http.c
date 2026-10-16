/* responsible for building the http responses */


    const char* header_template = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html; charset=UTF_8\r\n"
        "Tansfer-Encoding: chunked\r\n"       
        "Connection: keep-alive\r\n"
        "\r\n";

