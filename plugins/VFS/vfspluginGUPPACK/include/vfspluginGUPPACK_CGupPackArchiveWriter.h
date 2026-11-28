/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#include "vfspluginGUPPACK_macros.h"
#define GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_MACROS_H ? */

#ifndef GUCEF_VFS_CIARCHIVEWRITER_H
#include "gucefVFS_CIArchiveWriter.h"
#define GUCEF_VFS_CIARCHIVEWRITER_H
#endif /* GUCEF_VFS_CIARCHIVEWRITER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDER_H
#include "gucefGUPPACK_CGupPackBuilder.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/** the guppack library, which holds the format and everything that does not need the VFS */
namespace PACKLIB = ::GUCEF::GUPPACK;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes a guppack through the generic archive writer interface of the VFS.
 *
 *  The entry settings of the interface map as follows: COMPRESSION_STORE stores the entry as is and
 *  COMPRESSION_DEFLATE compresses every block with deflate. A codec of the GUCEF codec registry can be chosen with
 *  'compressionCodecName' ("family/type", for example "CompressionCodec/zstd") and the parameters of that codec in
 *  'compressionCodecParameters'. Parameters whose name starts with "guppack." are not passed to the codec but
 *  steer the writer: "guppack.scope" = "block" (the default) or "stream" (one compressed stream per entry),
 *  "guppack.passthrough" = "true" and "guppack.archiveType" = the VFS archive type of an entry that is an
 *  archive, for example "guppack".
 *  Settings of the pack itself are given before Open() with SetBuilderSettings().
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackArchiveWriter : public VFS::CIArchiveWriter
{
    public:

    CGupPackArchiveWriter( void );

    virtual ~CGupPackArchiveWriter() GUCEF_VIRTUAL_OVERRIDE;

    void SetBuilderSettings( const PACKLIB::CGupPackBuilderSettings& settings );

    virtual bool Open( CORE::CIOAccess& output ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool AddFile( const CORE::CString& nameInArchive                ,
                          CORE::CIOAccess& source                           ,
                          const VFS::CArchiveWriterEntrySettings& settings  ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool AddDirectory( const CORE::CString& nameInArchive      ,
                               const CORE::CDateTime& modificationTime ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Close( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsOpen( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetArchiveType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackArchiveWriter( const CGupPackArchiveWriter& src );
    CGupPackArchiveWriter& operator=( const CGupPackArchiveWriter& src );

    private:

    PACKLIB::CGupPackBuilderSettings m_builderSettings;
    PACKLIB::CGupPackBuilder* m_builder;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H ? */
