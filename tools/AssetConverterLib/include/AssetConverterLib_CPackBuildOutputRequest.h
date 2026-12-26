/*
 *  AssetConverterLib: what an output is written from
 *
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIPackBuildKeySource;
class CIPackBuildObserver;
class CPackBuildConfiguration;
class CPackBuildStagedContent;

/*-------------------------------------------------------------------------*/

typedef GUCEF::map< CORE::CString, CORE::CDynamicBuffer > TPackBuildFileBytesMap;   /**< by path in the pack */

/*-------------------------------------------------------------------------*/

/** what an output is written from */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildOutputRequest
{
    public:

    CPackBuildOutputRequest( void );

    /** Not owned */
    const CPackBuildStagedContent* GetContent( void ) const { return m_content; }
    void SetContent( const CPackBuildStagedContent* value ) { m_content = value; }

    /** Not owned */
    const CPackBuildConfiguration* GetConfiguration( void ) const { return m_configuration; }
    void SetConfiguration( const CPackBuildConfiguration* value ) { m_configuration = value; }

    /** Not owned; needed for a signed or protected output */
    CIPackBuildKeySource* GetKeySource( void ) const { return m_keySource; }
    void SetKeySource( CIPackBuildKeySource* value ) { m_keySource = value; }

    /** Not owned, may be NULL */
    CIPackBuildObserver* GetObserver( void ) const { return m_observer; }
    void SetObserver( CIPackBuildObserver* value ) { m_observer = value; }

    /** The final name; an existing output is replaced only by a verified one */
    const CORE::CString& GetOutputVfsPath( void ) const { return m_outputVfsPath; }
    void SetOutputVfsPath( const CORE::CString& value ) { m_outputVfsPath = value; }

    UInt32 GetMaxThreads( void ) const { return m_maxThreads; }
    void SetMaxThreads( UInt32 value ) { m_maxThreads = value; }

    /** Not owned, may be NULL: gets the bytes, as mounted, of the entries whose paths it has */
    TPackBuildFileBytesMap* GetReadBack( void ) const { return m_readBack; }
    void SetReadBack( TPackBuildFileBytesMap* value ) { m_readBack = value; }

    private:

    const CPackBuildStagedContent* m_content;
    const CPackBuildConfiguration* m_configuration;
    CIPackBuildKeySource* m_keySource;
    CIPackBuildObserver* m_observer;
    CORE::CString m_outputVfsPath;
    UInt32 m_maxThreads;
    TPackBuildFileBytesMap* m_readBack;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H ? */
