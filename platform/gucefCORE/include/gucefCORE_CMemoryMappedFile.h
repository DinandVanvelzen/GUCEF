/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_CORE_CMEMORYMAPPEDFILE_H
#define GUCEF_CORE_CMEMORYMAPPEDFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A read-only file whose byte ranges can be mapped into the address space.
 *
 *  Only a range of the file is mapped at a time, so a file larger than the address space of the process (32 bit
 *  targets) can be used through a small number of windows. A view owns its mapping: it stays valid until the last
 *  reference to it is released, also when the file object was closed or destroyed in the meantime.
 *
 *  MapView() can be called from any number of threads at the same time. Open() and Close() are not thread safe
 *  with respect to the other members.
 *
 *  Notes for users of views:
 *  - the bytes of a view are those of the file as it is. Another process that truncates or rewrites the file
 *    changes or removes the bytes, and reading a removed page raises a bus error (POSIX) or an in-page error
 *    (Windows). Data that has to be trusted is copied out of the view first and then checked and used from the copy;
 *    a view is never parsed in place.
 *  - on Windows the file is opened with read sharing only, so that no other process can write to it while it is open.
 */
class GUCEF_CORE_PUBLIC_CPP CMemoryMappedFile
{
    public:

    /** a mapped range of the file */
    class GUCEF_CORE_PUBLIC_CPP CView
    {
        public:

        ~CView();

        /** the first byte of the range that was asked for */
        const void* GetData( void ) const;

        /** the number of bytes of the range that was asked for */
        UInt64 GetSize( void ) const;

        /** the offset in the file of the first byte */
        UInt64 GetFileOffset( void ) const;

        /** a hint that the pages of the view are going to be read soon, no effect where the platform has no such call */
        void PrefetchHint( void ) const;

        /** a hint that the pages of the view are not needed for now and may be dropped by the system */
        void DiscardHint( void ) const;

        private:

        friend class CMemoryMappedFile;

        CView( void* mappingBase, UInt64 mappingSize, UInt64 delta, UInt64 size, UInt64 fileOffset );
        CView( const CView& src );
        CView& operator=( const CView& src );

        void* m_mappingBase;        /**< the page aligned start of the mapping */
        UInt64 m_mappingSize;       /**< the size of the mapping as the system has it */
        UInt64 m_delta;             /**< the bytes between the start of the mapping and the first byte of the range */
        UInt64 m_size;
        UInt64 m_fileOffset;
    };

    typedef CTSharedPtr< CView, MT::CMutex > TViewPtr;

    CMemoryMappedFile( void );

    ~CMemoryMappedFile();

    /** opens an existing file for reading, false if that is not possible */
    bool Open( const CString& path );

    void Close( void );

    bool IsOpen( void ) const;

    /** the size of the file at the time that it was opened */
    UInt64 GetFileSize( void ) const;

    /**
     *  Maps a range of the file. The range has to lie within the file and may not be empty.
     *  Returns a null pointer when the range is invalid or the system has no room for the mapping.
     */
    TViewPtr MapView( UInt64 offset, UInt64 size ) const;

    /** the granularity in bytes with which the system maps: views are cheapest when offsets are a multiple of it */
    static UInt64 GetMappingGranularity( void );

    private:

    CMemoryMappedFile( const CMemoryMappedFile& src );
    CMemoryMappedFile& operator=( const CMemoryMappedFile& src );

    struct SPlatformData;

    SPlatformData* m_platform;
    UInt64 m_fileSize;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CMEMORYMAPPEDFILE_H ? */
