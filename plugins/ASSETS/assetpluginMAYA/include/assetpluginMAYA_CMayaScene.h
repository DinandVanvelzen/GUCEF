/*
 *  assetpluginMAYA: CMayaScene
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#include "assetpluginMAYA_CMayaNode.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H ? */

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
 *  What a Maya scene file holds, independent of its encoding: the nodes with their attributes, the connections between
 *  the plugs of nodes, the units and the facts of the file. Both readers (ASCII and binary) fill it.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaScene
{
    public:

    CMayaScene( void );

    ~CMayaScene();

    /** Adds a node; its path follows from its parent when that exists. The index of the node */
    UInt32 AddNode( const CORE::CString& type, const CORE::CString& name, const CORE::CString& parent );

    UInt32 GetNodeCount( void ) const;

    const CMayaNode& GetNode( UInt32 index ) const;

    CMayaNode& GetNode( UInt32 index );

    /** The node of a name or path; -1 when there is none. A short name that two nodes have gives the first one */
    Int32 FindNode( const CORE::CString& nameOrPath ) const;

    /** Renames the node, keeping its children attached */
    void RenameNode( UInt32 index, const CORE::CString& newName );

    void SetParent( UInt32 index, const CORE::CString& parent );

    void AddConnection( const CORE::CString& source, const CORE::CString& destination );

    UInt32 GetConnectionCount( void ) const;

    const CORE::CString& GetConnectionSource( UInt32 index ) const;

    const CORE::CString& GetConnectionDestination( UInt32 index ) const;

    /** The unit of lengths ("centimeter"), of angles ("degree") and of time ("film"), as the file gives them */
    const CORE::CString& GetLinearUnit( void ) const;
    const CORE::CString& GetAngularUnit( void ) const;
    const CORE::CString& GetTimeUnit( void ) const;
    void SetUnits( const CORE::CString& linear, const CORE::CString& angular, const CORE::CString& time );

    /** The number of lengths of the linear unit in a metre; 100 for centimetres. 0 for a name that is not a unit */
    Float64 GetUnitsPerMetre( void ) const;

    /** The number of radians in one unit of angle */
    Float64 GetRadiansPerAngleUnit( void ) const;

    /** The frames per second of the time unit; 24 for "film". 0 for a name that is not a unit */
    Float64 GetFramesPerSecond( void ) const;

    /** The version of Maya that wrote the file, as text, empty when the file does not say */
    const CORE::CString& GetVersion( void ) const;
    void SetVersion( const CORE::CString& version );

    void AddFileInfo( const CORE::CString& key, const CORE::CString& value );
    UInt32 GetFileInfoCount( void ) const;
    const CORE::CString& GetFileInfoKey( UInt32 index ) const;
    const CORE::CString& GetFileInfoValue( UInt32 index ) const;

    private:

    CMayaScene( const CMayaScene& src );
    CMayaScene& operator=( const CMayaScene& src );

    void UpdatePath( UInt32 index, UInt32 depth );

    GUCEF::vector< CMayaNode > m_nodes;
    GUCEF::map< CORE::CString, UInt32 > m_byPath;
    GUCEF::map< CORE::CString, UInt32 > m_byName;
    GUCEF::vector< CORE::CString > m_sources;
    GUCEF::vector< CORE::CString > m_destinations;
    CORE::CString m_linearUnit;
    CORE::CString m_angularUnit;
    CORE::CString m_timeUnit;
    CORE::CString m_version;
    GUCEF::vector< CORE::CString > m_infoKeys;
    GUCEF::vector< CORE::CString > m_infoValues;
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

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H ? */
