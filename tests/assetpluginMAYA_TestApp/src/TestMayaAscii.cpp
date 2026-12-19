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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestMayaSupport.h"
#include "TestMayaAscii.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static GUCEF::CORE::CString
Number( GUCEF::Float64 value )
{
    return GUCEF::CORE::DoubleToString( value );
}

/*-------------------------------------------------------------------------*/

CTestMayaAscii::CTestMayaAscii( void )
    : m_text()
{

}

/*-------------------------------------------------------------------------*/

void
CTestMayaAscii::Header( const CORE::CString& version, const CORE::CString& linear, const CORE::CString& angular, const CORE::CString& time )
{
    m_text += "//Maya ASCII " + version + " scene\n";
    m_text += "//Name: synthetic.ma\n";
    m_text += "requires maya \"" + version + "\";\n";
    m_text += "currentUnit -l " + linear + " -a " + angular + " -t " + time + ";\n";
    m_text += "fileInfo \"application\" \"maya\";\n";
    m_text += "fileInfo \"product\" \"Maya " + version + "\";\n";
}

/*-------------------------------------------------------------------------*/

void
CTestMayaAscii::Line( const CORE::CString& text )
{
    m_text += text + "\n";
}

/*-------------------------------------------------------------------------*/

void
CTestMayaAscii::CreateNode( const CORE::CString& type, const CORE::CString& name, const CORE::CString& parent, bool shared )
{
    m_text += "createNode " + type + ( shared ? " -s" : "" ) + " -n \"" + name + "\"";
    if ( !parent.IsNULLOrEmpty() )
        m_text += " -p \"" + parent + "\"";
    m_text += ";\n";
}

/*-------------------------------------------------------------------------*/

void
CTestMayaAscii::SetAttr( const CORE::CString& plug, const CORE::CString& values )
{
    m_text += "\tsetAttr \"" + plug + "\" " + values + ";\n";
}

/*-------------------------------------------------------------------------*/

void
CTestMayaAscii::ConnectAttr( const CORE::CString& source, const CORE::CString& destination, bool nextAvailable )
{
    m_text += "connectAttr \"" + source + "\" \"" + destination + "\"" + ( nextAvailable ? " -na" : "" ) + ";\n";
}

/*-------------------------------------------------------------------------*/

void
CTestMayaAscii::SetMeshGeometry( const CORE::CString& shape, const vector< Float64 >& positions, const vector< vector< UInt32 > >& faces, bool soft, const vector< Float64 >& uvs )
{
    m_text += "select -ne \"" + shape + "\";\n";
    const UInt32 pointCount = (UInt32) ( positions.size() / 3 );
    m_text += "\tsetAttr -s " + CORE::UInt32ToString( pointCount ) + " \".vt[0:" + CORE::UInt32ToString( pointCount - 1 ) + "]\" ";
    for ( size_t p=0; p<positions.size(); ++p )
        m_text += ( 0 == p ? "" : " " ) + Number( positions[ p ] );
    m_text += ";\n";

    // the edges: the first time that two points are joined makes the edge, in the direction it was met
    vector< UInt32 > edgeStart;
    vector< UInt32 > edgeEnd;
    vector< vector< Int32 > > faceEdges( faces.size() );
    for ( size_t f=0; f<faces.size(); ++f )
    {
        for ( size_t c=0; c<faces[ f ].size(); ++c )
        {
            const UInt32 a = faces[ f ][ c ];
            const UInt32 b = faces[ f ][ ( c + 1 ) % faces[ f ].size() ];
            Int32 found = 0;
            bool isFound = false;
            for ( size_t e=0; e<edgeStart.size() && !isFound; ++e )
            {
                if ( edgeStart[ e ] == a && edgeEnd[ e ] == b )
                {
                    found = (Int32) e;
                    isFound = true;
                }
                else if ( edgeStart[ e ] == b && edgeEnd[ e ] == a )
                {
                    found = -(Int32) e - 1;
                    isFound = true;
                }
            }
            if ( !isFound )
            {
                edgeStart.push_back( a );
                edgeEnd.push_back( b );
                found = (Int32) edgeStart.size() - 1;
            }
            faceEdges[ f ].push_back( found );
        }
    }
    m_text += "\tsetAttr -s " + CORE::UInt32ToString( (UInt32) edgeStart.size() ) + " \".ed[0:" + CORE::UInt32ToString( (UInt32) edgeStart.size() - 1 ) + "]\" ";
    for ( size_t e=0; e<edgeStart.size(); ++e )
        m_text += ( 0 == e ? "" : " " ) + CORE::UInt32ToString( edgeStart[ e ] ) + " " + CORE::UInt32ToString( edgeEnd[ e ] ) + ( soft ? " 1" : " 0" );
    m_text += ";\n";

    // the texture coordinates: one per corner
    UInt32 corner = 0;
    if ( !uvs.empty() )
    {
        const UInt32 uvCount = (UInt32) ( uvs.size() / 2 );
        m_text += "\tsetAttr \".uvst[0].uvsn\" -type \"string\" \"map1\";\n";
        m_text += "\tsetAttr -s " + CORE::UInt32ToString( uvCount ) + " \".uvst[0].uvsp[0:" + CORE::UInt32ToString( uvCount - 1 ) + "]\" -type \"float2\" ";
        for ( size_t u=0; u<uvs.size(); ++u )
            m_text += ( 0 == u ? "" : " " ) + Number( uvs[ u ] );
        m_text += ";\n";
    }

    m_text += "\tsetAttr -s " + CORE::UInt32ToString( (UInt32) faces.size() ) + " \".fc[0:" + CORE::UInt32ToString( (UInt32) faces.size() - 1 ) + "]\" -type \"polyFaces\"\n";
    for ( size_t f=0; f<faces.size(); ++f )
    {
        m_text += "\t\tf " + CORE::UInt32ToString( (UInt32) faceEdges[ f ].size() );
        for ( size_t c=0; c<faceEdges[ f ].size(); ++c )
            m_text += " " + CORE::Int32ToString( faceEdges[ f ][ c ] );
        if ( !uvs.empty() )
        {
            m_text += "\n\t\tmu 0 " + CORE::UInt32ToString( (UInt32) faces[ f ].size() );
            for ( size_t c=0; c<faces[ f ].size(); ++c )
                m_text += " " + CORE::UInt32ToString( corner++ );
        }
        m_text += f + 1 < faces.size() ? "\n" : "";
    }
    m_text += ";\n";
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestMayaAscii::GetText( void ) const
{
    return m_text;
}

/*-------------------------------------------------------------------------*/

bool
CTestMayaAscii::WriteToFile( const CORE::CString& relativePath ) const
{
    return WriteWorkFile( relativePath, m_text.C_String(), m_text.ByteSize() > 0 ? m_text.ByteSize() - 1 : 0 );
}

/*-------------------------------------------------------------------------*/
