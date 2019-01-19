#ifndef MACROS_H
#define MACROS_H

#define QFCAST(__arg__) static_cast<qreal>(__arg__)

#define BYTE_ARRAY_READ(__array__, __member__, __pos__)   memcpy(reinterpret_cast<char*>(&__member__), &__array__.data()[__pos__], sizeof(__member__)); __pos__ += sizeof(__member__);
#define BYTE_ARRAY_APPEND(__array__, __value__)   __array__ += QByteArray(reinterpret_cast<char*>(&__value__), sizeof(__value__))

#endif // MACROS_H
