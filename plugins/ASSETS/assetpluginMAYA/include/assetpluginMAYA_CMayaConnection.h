/*
 *  assetpluginMAYA: CMayaConnection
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTION_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  One connection between two plugs of nodes of a scene: the node and the attribute of the source and of the destination, with
 *  the index of the last segment of the attribute (-1 for none). The nodes are indices in the scene.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaConnection
{
    public:

    CMayaConnection( void );

    CMayaConnection( Int32 sourceNode, const CORE::CString& sourceKey, Int32 sourceIndex, Int32 destinationNode, const CORE::CString& destinationKey, Int32 destinationIndex );

    ~CMayaConnection();

    Int32 GetSourceNode( void ) const;

    const CORE::CString& GetSourceKey( void ) const;

    Int32 GetSourceIndex( void ) const;

    Int32 GetDestinationNode( void ) const;

    const CORE::CString& GetDestinationKey( void ) const;

    Int32 GetDestinationIndex( void ) const;

    private:

    Int32 m_sourceNode;
    CORE::CString m_sourceKey;
    Int32 m_sourceIndex;
    Int32 m_destinationNode;
    CORE::CString m_destinationKey;
    Int32 m_destinationIndex;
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

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTION_H ? */
