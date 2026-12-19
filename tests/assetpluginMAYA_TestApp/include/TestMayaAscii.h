/*
 *  assetpluginMAYA_TestApp: writer of synthetic Maya ASCII scene files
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_TESTAPP_TESTMAYAASCII_H
#define GUCEF_ASSETPLUGIN_MAYA_TESTAPP_TESTMAYAASCII_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Builds the text of a Maya ASCII file: the commands of a scene, the way Maya writes them. The mesh helper writes the points,
 *  the edges (with the faces as lists of edges, a negative number for the edge reversed), the faces and the texture
 *  coordinates of a polygon mesh from faces given as lists of points.
 */
class CTestMayaAscii
{
    public:

    CTestMayaAscii( void );

    /** The first comment, the "requires" and "currentUnit" commands */
    void Header( const GUCEF::CORE::CString& version, const GUCEF::CORE::CString& linear, const GUCEF::CORE::CString& angular, const GUCEF::CORE::CString& time );

    /** Adds the text of a line as it is */
    void Line( const GUCEF::CORE::CString& text );

    void CreateNode( const GUCEF::CORE::CString& type, const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& parent = GUCEF::CORE::CString::Empty, bool shared = false );

    /** "setAttr plug values;": the values are the text after the plug, with the flags of the type when it has one */
    void SetAttr( const GUCEF::CORE::CString& plug, const GUCEF::CORE::CString& values );

    void ConnectAttr( const GUCEF::CORE::CString& source, const GUCEF::CORE::CString& destination, bool nextAvailable = false );

    /**
     *  The geometry of a mesh shape that was created before: positions are three numbers per point, 'faces' list the points of
     *  every face, 'soft' is the smoothness that every edge gets, 'uvs' are two numbers per corner of the faces (or empty).
     */
    void SetMeshGeometry( const GUCEF::CORE::CString& shape, const GUCEF::vector< GUCEF::Float64 >& positions, const GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > >& faces, bool soft, const GUCEF::vector< GUCEF::Float64 >& uvs );

    const GUCEF::CORE::CString& GetText( void ) const;

    /** Writes the text as a file below the work folder */
    bool WriteToFile( const GUCEF::CORE::CString& relativePath ) const;

    private:

    GUCEF::CORE::CString m_text;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_TESTAPP_TESTMAYAASCII_H ? */
