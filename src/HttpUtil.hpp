#pragma once

#include <QByteArray>
#include <QCryptographicHash>
#include <QList>

namespace HttpUtil {

inline constexpr qsizetype kMaxHeaderBytes = 64 * 1024;

inline QByteArray reasonPhrase(int statusCode) {
    switch (statusCode) {
    case 100: return "Continue";
    case 101: return "Switching Protocols";
    case 200: return "OK";
    case 201: return "Created";
    case 202: return "Accepted";
    case 204: return "No Content";
    case 206: return "Partial Content";
    case 301: return "Moved Permanently";
    case 302: return "Found";
    case 304: return "Not Modified";
    case 307: return "Temporary Redirect";
    case 308: return "Permanent Redirect";
    case 400: return "Bad Request";
    case 401: return "Unauthorized";
    case 403: return "Forbidden";
    case 404: return "Not Found";
    case 405: return "Method Not Allowed";
    case 408: return "Request Timeout";
    case 409: return "Conflict";
    case 411: return "Length Required";
    case 413: return "Payload Too Large";
    case 414: return "URI Too Long";
    case 415: return "Unsupported Media Type";
    case 422: return "Unprocessable Content";
    case 429: return "Too Many Requests";
    case 431: return "Request Header Fields Too Large";
    case 500: return "Internal Server Error";
    case 501: return "Not Implemented";
    case 502: return "Bad Gateway";
    case 503: return "Service Unavailable";
    case 504: return "Gateway Timeout";
    default: return statusCode < 400 ? "OK" : "Error";
    }
}

inline QByteArray statusLine(int statusCode) {
    return "HTTP/1.1 " + QByteArray::number(statusCode) + " " + reasonPhrase(statusCode) + "\r\n";
}

// Compares digests with a fixed number of byte operations so response timing
// does not leak how many leading characters of a token matched.
inline bool constantTimeEquals(const QByteArray& a, const QByteArray& b) {
    const QByteArray ha = QCryptographicHash::hash(a, QCryptographicHash::Sha256);
    const QByteArray hb = QCryptographicHash::hash(b, QCryptographicHash::Sha256);
    unsigned char diff = 0;
    for (qsizetype i = 0; i < ha.size() && i < hb.size(); ++i) {
        diff |= static_cast<unsigned char>(ha[i] ^ hb[i]);
    }
    return diff == 0 && ha.size() == hb.size() && a.size() == b.size();
}

inline QByteArray findHeader(const QByteArray& rawHeaders, const QByteArray& lowerName) {
    const QList<QByteArray> lines = rawHeaders.split('\n');
    for (qsizetype i = 1; i < lines.size(); ++i) {
        const QByteArray line = lines[i].trimmed();
        const qsizetype colon = line.indexOf(':');
        if (colon == -1) continue;
        if (line.left(colon).trimmed().toLower() == lowerName) {
            return line.mid(colon + 1).trimmed();
        }
    }
    return {};
}

inline bool isSafeRequestTarget(const QByteArray& target) {
    if (target.isEmpty() || target[0] != '/') return false;
    for (char c : target) {
        const unsigned char uc = static_cast<unsigned char>(c);
        if (uc <= 0x20 || uc == 0x7f) return false;
    }
    for (QByteArray segment : target.toLower().split('/')) {
        segment.replace("%2e", ".");
        if (segment == "..") return false;
    }
    return true;
}

struct ChunkedResult {
    enum Status { Incomplete, Complete, Malformed, TooLarge };
    Status status = Incomplete;
    qsizetype consumed = 0;
    QByteArray body;
};

inline ChunkedResult decodeChunkedBody(const QByteArray& data, qsizetype bodyStart, qint64 maxBodyBytes) {
    ChunkedResult res;
    qsizetype pos = bodyStart;
    qint64 total = 0;

    while (true) {
        const qsizetype lineEnd = data.indexOf("\r\n", pos);
        if (lineEnd == -1) {
            if (data.size() - pos > 1024) res.status = ChunkedResult::Malformed;
            return res;
        }

        QByteArray sizeLine = data.mid(pos, lineEnd - pos);
        const qsizetype semi = sizeLine.indexOf(';');
        if (semi != -1) sizeLine.truncate(semi);
        sizeLine = sizeLine.trimmed();

        bool ok = false;
        const qint64 chunkSize = sizeLine.toLongLong(&ok, 16);
        if (!ok || chunkSize < 0) {
            res.status = ChunkedResult::Malformed;
            return res;
        }

        if (chunkSize == 0) {
            const qsizetype end = data.indexOf("\r\n\r\n", lineEnd);
            if (end == -1) return res;
            res.status = ChunkedResult::Complete;
            res.consumed = end + 4;
            return res;
        }

        if (total + chunkSize > maxBodyBytes) {
            res.status = ChunkedResult::TooLarge;
            return res;
        }

        const qsizetype chunkStart = lineEnd + 2;
        if (data.size() < chunkStart + chunkSize + 2) return res;
        if (data[chunkStart + chunkSize] != '\r' || data[chunkStart + chunkSize + 1] != '\n') {
            res.status = ChunkedResult::Malformed;
            return res;
        }

        res.body.append(data.constData() + chunkStart, static_cast<qsizetype>(chunkSize));
        total += chunkSize;
        pos = chunkStart + chunkSize + 2;
    }
}

} // namespace HttpUtil
