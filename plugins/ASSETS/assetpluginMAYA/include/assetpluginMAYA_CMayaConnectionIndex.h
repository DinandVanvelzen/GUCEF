/*
 *  assetpluginMAYA: CMayaConnectionIndex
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#include "assetpluginMAYA_CMayaScene.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTION_H
#include "assetpluginMAYA_CMayaConnection.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTION_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTION_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The connections of a scene with their plugs resolved to nodes, and per node the connections that start and end in it.
 *  The connections whose nodes the scene does not have are left out.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaConnectionIndex
{
    public:

    typedef GUCEF::vector< UInt32 > TIndexVector;

    explicit CMayaConnectionIndex( const CMayaScene& scene );

    ~CMayaConnectionIndex();

    UInt32 GetCount( void ) const;

    const CMayaConnection& Get( UInt32 index ) const;

    /** The connections that start in the node */
    const TIndexVector& GetFrom( UInt32 node ) const;

    /** The connections that end in the node */
    const TIndexVector& GetInto( UInt32 node ) const;

    /** The first connection into the attribute (with the index of its last segment when 'index' is not negative); -1 for none */
    Int32 FindInto( UInt32 node, const char* key, Int32 index = -1 ) const;

    /** The node that the first connection into the attribute starts in; -1 for none */
    Int32 FindSource( UInt32 node, const char* key, Int32 index = -1 ) const;

    /** The number of connections of the scene that were left out */
    UInt32 GetLeftOutCount( void ) const;

    private:

    CMayaConnectionIndex( const CMayaConnectionIndex& src );
    CMayaConnectionIndex& operator=( const CMayaConnectionIndex& src );

    GUCEF::vector< CMayaConnection > m_connections;
    GUCEF::vector< TIndexVector > m_from;
    GUCEF::vector< TIndexVector > m_into;
    TIndexVector m_none;
    UInt32 m_leftOut;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H ? */
