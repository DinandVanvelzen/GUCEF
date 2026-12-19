/*
 *  assetpluginABC_TestApp: builder of synthetic Alembic archives of the Ogawa layout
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
#include <float.h>
#include <math.h>
#include "TestAbcSupport.h"
#include "TestAbcBuilder.h"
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

static const UInt64 DataFlag = 0x8000000000000000ULL;
static const UInt32 MaxIndexedMetaData = 254;

/*-------------------------------------------------------------------------*/

static void
PutUInt32( vector< UInt8 >& out, UInt32 value )
{
    for ( UInt32 b=0; b<4; ++b )
        out.push_back( (UInt8) ( ( value >> ( 8 * b ) ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

static void
PutUInt64( vector< UInt8 >& out, UInt64 value )
{
    for ( UInt32 b=0; b<8; ++b )
        out.push_back( (UInt8) ( ( value >> ( 8 * b ) ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

static void
PutFloat64( vector< UInt8 >& out, Float64 value )
{
    UInt8 bytes[ 8 ];
    memcpy( bytes, &value, 8 );
    out.insert( out.end(), bytes, bytes + 8 );
}

/*-------------------------------------------------------------------------*/

static void
PutText( vector< UInt8 >& out, const CORE::CString& text )
{
    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    for ( UInt32 c=0; c<length; ++c )
        out.push_back( (UInt8) text.C_String()[ c ] );
}

/*-------------------------------------------------------------------------*/

static void
PutHinted( vector< UInt8 >& out, UInt32 hint, UInt32 value )
{
    const UInt32 size = 0 == hint ? 1 : ( 1 == hint ? 2 : 4 );
    for ( UInt32 b=0; b<size; ++b )
        out.push_back( (UInt8) ( ( value >> ( 8 * b ) ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

static UInt32
GetHint( UInt32 maxValue )
{
    return maxValue < 256 ? 0 : ( maxValue < 65536 ? 1 : 2 );
}

/*-------------------------------------------------------------------------*/

CTestAbcBuilder::CObject::CObject( void )
    : name()
    , metaData()
    , parent( 0 )
    , children()
    , properties( CTestAbcProperty::Compound( "" ) )
{
}

/*-------------------------------------------------------------------------*/

CTestAbcBuilder::CTimeSampling::CTimeSampling( void )
    : timePerCycle( 1.0 )
    , times( 1, 0.0 )
    , maxSamples( 1 )
{
}

/*-------------------------------------------------------------------------*/

CTestAbcBuilder::CTestAbcBuilder( void )
    : m_objects()
    , m_timeSamplings()
    , m_indexedMetaData()
    , m_out()
    , m_libraryVersion( 10709 )
    , m_fileVersion( 0 )
    , m_archiveMetaData()
    , m_inlineMetaData( false )
{
    // the sampling 0 is the one of the properties that do not change, with a sample at time 0
    m_timeSamplings.push_back( CTimeSampling() );
    CObject top;
    top.name = "ABC";
    m_objects.push_back( top );
}

/*-------------------------------------------------------------------------*/

void CTestAbcBuilder::SetLibraryVersion( UInt32 version ) { m_libraryVersion = version; }
void CTestAbcBuilder::SetFileVersion( UInt32 version ) { m_fileVersion = version; }
void CTestAbcBuilder::SetArchiveMetaData( const CORE::CString& metaData ) { m_archiveMetaData = metaData; }
void CTestAbcBuilder::SetInlineMetaData( bool inlineMetaData ) { m_inlineMetaData = inlineMetaData; }

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddUniformTimeSampling( Float64 timePerCycle, Float64 startTime )
{
    CTimeSampling sampling;
    sampling.timePerCycle = timePerCycle;
    sampling.times.assign( 1, startTime );
    sampling.maxSamples = 1;
    m_timeSamplings.push_back( sampling );
    return (UInt32) ( m_timeSamplings.size() - 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddAcyclicTimeSampling( const vector< Float64 >& times )
{
    CTimeSampling sampling;
    sampling.timePerCycle = DBL_MAX / 32.0;
    sampling.times = times;
    sampling.maxSamples = (UInt32) times.size();
    m_timeSamplings.push_back( sampling );
    return (UInt32) ( m_timeSamplings.size() - 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddObject( const CORE::CString& name, const CORE::CString& metaData, UInt32 parent )
{
    CObject object;
    object.name = name;
    object.metaData = metaData;
    object.parent = parent;
    m_objects.push_back( object );
    const UInt32 index = (UInt32) ( m_objects.size() - 1 );
    m_objects[ parent ].children.push_back( index );
    return index;
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty&
CTestAbcBuilder::GetProperties( UInt32 object )
{
    return m_objects[ object ].properties;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddXform( const CORE::CString& name, UInt32 parent, const vector< UInt8 >& operations, const vector< vector< Float64 > >& samples, UInt32 timeSampling, bool inherits )
{
    const UInt32 object = AddObject( name, "schema=AbcGeom_Xform_v3;schemaObjTitle=AbcGeom_Xform_v3:.xform", parent );
    CTestAbcProperty xform = CTestAbcProperty::Compound( ".xform", "schema=AbcGeom_Xform_v3" );
    CTestAbcProperty ops = CTestAbcProperty::Array( ".ops", CTestAbcProperty::POD_UINT8, 1 );
    vector< Float64 > encoded;
    for ( size_t o=0; o<operations.size(); ++o )
        encoded.push_back( operations[ o ] );
    ops.AddNumbers( encoded );
    xform.AddChild( ops );
    const UInt32 channels = samples.empty() ? 0 : (UInt32) samples[ 0 ].size();
    CTestAbcProperty values = CTestAbcProperty::Scalar( ".vals", CTestAbcProperty::POD_FLOAT64, channels, timeSampling );
    for ( size_t s=0; s<samples.size(); ++s )
        values.AddNumbers( samples[ s ] );
    xform.AddChild( values );
    CTestAbcProperty inheritsProperty = CTestAbcProperty::Scalar( ".inherits", CTestAbcProperty::POD_BOOLEAN, 1 );
    inheritsProperty.AddNumber( inherits ? 1.0 : 0.0 );
    xform.AddChild( inheritsProperty );
    m_objects[ object ].properties.AddChild( xform );
    return object;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddTranslation( const CORE::CString& name, UInt32 parent, Float64 x, Float64 y, Float64 z )
{
    vector< UInt8 > operations;
    operations.push_back( 1 << 4 );
    vector< vector< Float64 > > samples( 1 );
    samples[ 0 ].push_back( x );
    samples[ 0 ].push_back( y );
    samples[ 0 ].push_back( z );
    return AddXform( name, parent, operations, samples );
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty
CTestAbcBuilder::MakeParam( const CTestAbcParamSpec& spec, UInt32 timeSampling ) const
{
    const CORE::CString meta = spec.scope.IsNULLOrEmpty() ? CORE::CString::Empty : "geoScope=" + spec.scope;
    CTestAbcProperty values = CTestAbcProperty::Array( spec.indices.empty() ? spec.name : CORE::CString( ".vals" ), spec.pod, spec.extent, timeSampling, spec.indices.empty() ? meta : CORE::CString::Empty );
    for ( size_t s=0; s<spec.values.size(); ++s )
        values.AddNumbers( spec.values[ s ] );
    if ( spec.indices.empty() )
        return values;
    CTestAbcProperty compound = CTestAbcProperty::Compound( spec.name, meta );
    compound.AddChild( values );
    CTestAbcProperty indices = CTestAbcProperty::Array( ".indices", CTestAbcProperty::POD_UINT32, 1, timeSampling );
    indices.AddNumbers( spec.indices );
    compound.AddChild( indices );
    return compound;
}

/*-------------------------------------------------------------------------*/

void
CTestAbcBuilder::MakeGeometry( CTestAbcProperty& geom, const CTestAbcMeshSpec& spec ) const
{
    CTestAbcProperty positions = CTestAbcProperty::Array( "P", spec.positionPod, 3, spec.timeSampling );
    for ( size_t s=0; s<spec.positions.size(); ++s )
        positions.AddNumbers( spec.positions[ s ] );
    geom.AddChild( positions );

    CTestAbcProperty indices = CTestAbcProperty::Array( ".faceIndices", CTestAbcProperty::POD_INT32, 1, spec.timeSampling );
    for ( size_t s=0; s<spec.faceIndices.size(); ++s )
        indices.AddNumbers( spec.faceIndices[ s ] );
    geom.AddChild( indices );
    CTestAbcProperty counts = CTestAbcProperty::Array( ".faceCounts", CTestAbcProperty::POD_INT32, 1, spec.timeSampling );
    for ( size_t s=0; s<spec.faceCounts.size(); ++s )
        counts.AddNumbers( spec.faceCounts[ s ] );
    geom.AddChild( counts );

    if ( spec.uvs.IsUsed() )
        geom.AddChild( MakeParam( spec.uvs, spec.timeSampling ) );
    if ( spec.normals.IsUsed() )
        geom.AddChild( MakeParam( spec.normals, spec.timeSampling ) );
    if ( !spec.arbitrary.empty() )
    {
        CTestAbcProperty arbitrary = CTestAbcProperty::Compound( ".arbGeomParams" );
        for ( size_t a=0; a<spec.arbitrary.size(); ++a )
            arbitrary.AddChild( MakeParam( spec.arbitrary[ a ], spec.timeSampling ) );
        geom.AddChild( arbitrary );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddMesh( const CORE::CString& name, UInt32 parent, const CTestAbcMeshSpec& spec, bool subdivision )
{
    const UInt32 object = AddObject( name, subdivision ? "schema=AbcGeom_SubD_v1;schemaObjTitle=AbcGeom_SubD_v1:.geom" : "schema=AbcGeom_PolyMesh_v1;schemaObjTitle=AbcGeom_PolyMesh_v1:.geom", parent );
    CTestAbcProperty geom = CTestAbcProperty::Compound( ".geom", subdivision ? "schema=AbcGeom_SubD_v1" : "schema=AbcGeom_PolyMesh_v1" );
    MakeGeometry( geom, spec );
    if ( subdivision )
    {
        CTestAbcProperty scheme = CTestAbcProperty::Scalar( ".scheme", CTestAbcProperty::POD_STRING, 1 );
        CORE::CString::StringVector text;
        text.push_back( spec.scheme );
        scheme.AddStrings( text );
        geom.AddChild( scheme );
        if ( !spec.creaseIndices.empty() )
        {
            CTestAbcProperty creases = CTestAbcProperty::Array( ".creaseIndices", CTestAbcProperty::POD_INT32, 1, spec.timeSampling );
            creases.AddNumbers( spec.creaseIndices );
            geom.AddChild( creases );
        }
        if ( !spec.holes.empty() )
        {
            CTestAbcProperty holes = CTestAbcProperty::Array( ".holes", CTestAbcProperty::POD_INT32, 1, spec.timeSampling );
            holes.AddNumbers( spec.holes );
            geom.AddChild( holes );
        }
    }
    m_objects[ object ].properties.AddChild( geom );
    return object;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddFaceSet( const CORE::CString& name, UInt32 shape, const vector< Float64 >& faces )
{
    const UInt32 object = AddObject( name, "schema=AbcGeom_FaceSet_v1;schemaObjTitle=AbcGeom_FaceSet_v1:.faceset", shape );
    CTestAbcProperty set = CTestAbcProperty::Compound( ".faceset", "schema=AbcGeom_FaceSet_v1" );
    CTestAbcProperty list = CTestAbcProperty::Array( ".faces", CTestAbcProperty::POD_INT32, 1 );
    list.AddNumbers( faces );
    set.AddChild( list );
    m_objects[ object ].properties.AddChild( set );
    return object;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddCamera( const CORE::CString& name, UInt32 parent, const vector< vector< Float64 > >& samples, UInt32 timeSampling )
{
    const UInt32 object = AddObject( name, "schema=AbcGeom_Camera_v1;schemaObjTitle=AbcGeom_Camera_v1:.geom", parent );
    CTestAbcProperty geom = CTestAbcProperty::Compound( ".geom", "schema=AbcGeom_Camera_v1" );
    CTestAbcProperty core = CTestAbcProperty::Scalar( ".core", CTestAbcProperty::POD_FLOAT64, 16, timeSampling );
    for ( size_t s=0; s<samples.size(); ++s )
        core.AddNumbers( samples[ s ] );
    geom.AddChild( core );
    m_objects[ object ].properties.AddChild( geom );
    return object;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddPoints( const CORE::CString& name, UInt32 parent, const vector< Float64 >& positions )
{
    const UInt32 object = AddObject( name, "schema=AbcGeom_Points_v1;schemaObjTitle=AbcGeom_Points_v1:.geom", parent );
    CTestAbcProperty geom = CTestAbcProperty::Compound( ".geom", "schema=AbcGeom_Points_v1" );
    CTestAbcProperty points = CTestAbcProperty::Array( "P", CTestAbcProperty::POD_FLOAT32, 3 );
    points.AddNumbers( positions );
    geom.AddChild( points );
    m_objects[ object ].properties.AddChild( geom );
    return object;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::AddCurves( const CORE::CString& name, UInt32 parent, const vector< Float64 >& positions, const vector< Float64 >& pointCounts, UInt32 type, UInt32 periodicity, UInt32 basis )
{
    const UInt32 object = AddObject( name, "schema=AbcGeom_Curves_v2;schemaObjTitle=AbcGeom_Curves_v2:.geom", parent );
    CTestAbcProperty geom = CTestAbcProperty::Compound( ".geom", "schema=AbcGeom_Curves_v2" );
    CTestAbcProperty points = CTestAbcProperty::Array( "P", CTestAbcProperty::POD_FLOAT32, 3 );
    points.AddNumbers( positions );
    geom.AddChild( points );
    CTestAbcProperty counts = CTestAbcProperty::Array( "nVertices", CTestAbcProperty::POD_INT32, 1 );
    counts.AddNumbers( pointCounts );
    geom.AddChild( counts );
    CTestAbcProperty kind = CTestAbcProperty::Scalar( "curveBasisAndType", CTestAbcProperty::POD_UINT8, 4 );
    vector< Float64 > kindValues;
    kindValues.push_back( type );
    kindValues.push_back( periodicity );
    kindValues.push_back( basis );
    kindValues.push_back( 0 );
    kind.AddNumbers( kindValues );
    geom.AddChild( kind );
    m_objects[ object ].properties.AddChild( geom );
    return object;
}

/*-------------------------------------------------------------------------*/

void
CTestAbcBuilder::SetVisibility( UInt32 object, const vector< Float64 >& samples, UInt32 timeSampling )
{
    CTestAbcProperty visible = CTestAbcProperty::Scalar( "visible", CTestAbcProperty::POD_INT8, 1, timeSampling );
    for ( size_t s=0; s<samples.size(); ++s )
        visible.AddNumber( samples[ s ] );
    m_objects[ object ].properties.AddChild( visible );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestAbcBuilder::AppendData( const vector< UInt8 >& bytes )
{
    if ( bytes.empty() )
        return DataFlag;
    const UInt64 position = m_out.size();
    PutUInt64( m_out, bytes.size() );
    m_out.insert( m_out.end(), bytes.begin(), bytes.end() );
    return position | DataFlag;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestAbcBuilder::AppendGroup( const vector< UInt64 >& children )
{
    const UInt64 position = m_out.size();
    PutUInt64( m_out, children.size() );
    for ( size_t c=0; c<children.size(); ++c )
        PutUInt64( m_out, children[ c ] );
    return position;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcBuilder::GetMetaIndex( const CORE::CString& metaData )
{
    if ( metaData.IsNULLOrEmpty() )
        return 0;
    if ( m_inlineMetaData || metaData.ByteSize() > 256 )
        return 0xFF;
    for ( size_t m=0; m<m_indexedMetaData.size(); ++m )
        if ( m_indexedMetaData[ m ] == metaData )
            return (UInt32) ( m + 1 );
    if ( m_indexedMetaData.size() >= MaxIndexedMetaData )
        return 0xFF;
    m_indexedMetaData.push_back( metaData );
    return (UInt32) m_indexedMetaData.size();
}

/*-------------------------------------------------------------------------*/

static bool
SamplesDiffer( const CTestAbcProperty& property, size_t a, size_t b )
{
    if ( property.samples[ a ] != property.samples[ b ] )
        return true;
    return CTestAbcProperty::KIND_ARRAY == property.kind && property.dimensions[ a ] != property.dimensions[ b ];
}

/*-------------------------------------------------------------------------*/

void
CTestAbcBuilder::AppendHeader( vector< UInt8 >& out, const CTestAbcProperty& property )
{
    const bool compound = CTestAbcProperty::KIND_COMPOUND == property.kind;
    const UInt32 metaIndex = GetMetaIndex( property.metaData );
    const UInt32 metaSize = property.metaData.ByteSize() > 0 ? property.metaData.ByteSize() - 1 : 0;
    const UInt32 nameSize = property.name.ByteSize() > 0 ? property.name.ByteSize() - 1 : 0;
    const UInt32 count = (UInt32) property.samples.size();

    // the samples that differ from the sample before them: the stored samples are the first one and those from the first to the last
    UInt32 first = 0;
    UInt32 last = 0;
    UInt32 flags = 0;
    if ( !compound && count > 1 )
    {
        for ( UInt32 s=1; s<count; ++s )
        {
            if ( SamplesDiffer( property, s, s - 1 ) )
            {
                if ( 0 == first )
                    first = s;
                last = s;
            }
        }
        if ( 0 == first )
            flags = 0x0800;
        else if ( 1 != first || count - 1 != last )
            flags = 0x0200;
    }
    if ( !compound && property.timeSampling > 0 )
        flags |= 0x0100;

    UInt32 maxValue = nameSize;
    if ( !compound )
    {
        maxValue = maxValue > count ? maxValue : count;
        maxValue = maxValue > first ? maxValue : first;
        maxValue = maxValue > last ? maxValue : last;
        maxValue = maxValue > property.timeSampling ? maxValue : property.timeSampling;
    }
    if ( 0xFF == metaIndex )
        maxValue = maxValue > metaSize ? maxValue : metaSize;
    const UInt32 hint = GetHint( maxValue );

    UInt32 info = (UInt32) property.kind | ( hint << 2 ) | flags | ( metaIndex << 20 );
    if ( !compound )
        info |= ( (UInt32) property.pod << 4 ) | ( property.extent << 12 );
    PutUInt32( out, info );
    if ( !compound )
    {
        PutHinted( out, hint, count );
        if ( 0 != ( flags & 0x0200 ) )
        {
            PutHinted( out, hint, first );
            PutHinted( out, hint, last );
        }
        if ( 0 != ( flags & 0x0100 ) )
            PutHinted( out, hint, property.timeSampling );
    }
    PutHinted( out, hint, nameSize );
    PutText( out, property.name );
    if ( 0xFF == metaIndex )
    {
        PutHinted( out, hint, metaSize );
        PutText( out, property.metaData );
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CTestAbcBuilder::WriteProperty( const CTestAbcProperty& property )
{
    vector< UInt64 > children;
    if ( CTestAbcProperty::KIND_COMPOUND == property.kind )
    {
        vector< UInt8 > headers;
        for ( size_t c=0; c<property.children.size(); ++c )
        {
            children.push_back( WriteProperty( property.children[ c ] ) );
            AppendHeader( headers, property.children[ c ] );
        }
        children.push_back( AppendData( headers ) );
        return AppendGroup( children );
    }

    // the samples that are stored: the first, and the ones from the first to the last that differ from the sample before
    const size_t count = property.samples.size();
    vector< size_t > stored;
    if ( count > 0 )
        stored.push_back( 0 );
    size_t first = 0;
    size_t last = 0;
    for ( size_t s=1; s<count; ++s )
    {
        if ( SamplesDiffer( property, s, s - 1 ) )
        {
            if ( 0 == first )
                first = s;
            last = s;
        }
    }
    if ( first > 0 )
        for ( size_t s=first; s<=last; ++s )
            stored.push_back( s );

    for ( size_t s=0; s<stored.size(); ++s )
    {
        // the key of a sample, which the readers do not use, then the values
        vector< UInt8 > sample( 16, 0 );
        sample.insert( sample.end(), property.samples[ stored[ s ] ].begin(), property.samples[ stored[ s ] ].end() );
        children.push_back( AppendData( sample ) );
        if ( CTestAbcProperty::KIND_ARRAY == property.kind )
        {
            vector< UInt8 > dimensions;
            for ( size_t d=0; d<property.dimensions[ stored[ s ] ].size(); ++d )
                PutUInt64( dimensions, property.dimensions[ stored[ s ] ][ d ] );
            children.push_back( AppendData( dimensions ) );
        }
    }
    return AppendGroup( children );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestAbcBuilder::WriteObject( UInt32 object, EDamage damage )
{
    const CObject& source = m_objects[ object ];
    vector< UInt64 > children;
    children.push_back( WriteProperty( source.properties ) );
    vector< UInt8 > headers;
    for ( size_t c=0; c<source.children.size(); ++c )
    {
        const CObject& child = m_objects[ source.children[ c ] ];
        children.push_back( WriteObject( source.children[ c ], damage ) );
        const UInt32 nameSize = child.name.ByteSize() > 0 ? child.name.ByteSize() - 1 : 0;
        const UInt32 metaSize = child.metaData.ByteSize() > 0 ? child.metaData.ByteSize() - 1 : 0;
        PutUInt32( headers, nameSize );
        PutText( headers, child.name );
        const UInt32 metaIndex = GetMetaIndex( child.metaData );
        headers.push_back( (UInt8) metaIndex );
        if ( 0xFF == metaIndex )
        {
            PutUInt32( headers, metaSize );
            PutText( headers, child.metaData );
        }
    }
    if ( !source.children.empty() )
    {
        if ( DAMAGE_SHARED_GROUP == damage && 0 == object && children.size() >= 3 )
            children[ 2 ] = children[ 1 ];
        if ( DAMAGE_HEADERS_CUT == damage && 0 == object )
            headers.resize( 6 );
        // the hashes of the children, which the readers do not use
        headers.resize( headers.size() + 32, 0 );
        children.push_back( AppendData( headers ) );
    }
    return AppendGroup( children );
}

/*-------------------------------------------------------------------------*/

void
CTestAbcBuilder::Build( vector< UInt8 >& bytes, EDamage damage )
{
    m_out.clear();
    m_indexedMetaData.clear();
    // the header is filled in at the end
    m_out.resize( 16, 0 );

    vector< UInt64 > root;
    vector< UInt8 > blob;
    PutUInt32( blob, m_fileVersion );
    root.push_back( AppendData( blob ) );
    blob.clear();
    PutUInt32( blob, m_libraryVersion );
    root.push_back( AppendData( blob ) );
    root.push_back( WriteObject( 0, damage ) );
    blob.clear();
    PutText( blob, m_archiveMetaData );
    root.push_back( AppendData( blob ) );
    blob.clear();
    for ( size_t t=0; t<m_timeSamplings.size(); ++t )
    {
        PutUInt32( blob, m_timeSamplings[ t ].maxSamples );
        PutFloat64( blob, m_timeSamplings[ t ].timePerCycle );
        PutUInt32( blob, (UInt32) m_timeSamplings[ t ].times.size() );
        for ( size_t i=0; i<m_timeSamplings[ t ].times.size(); ++i )
            PutFloat64( blob, m_timeSamplings[ t ].times[ i ] );
    }
    root.push_back( AppendData( blob ) );
    blob.clear();
    for ( size_t m=0; m<m_indexedMetaData.size(); ++m )
    {
        blob.push_back( (UInt8) ( m_indexedMetaData[ m ].ByteSize() - 1 ) );
        PutText( blob, m_indexedMetaData[ m ] );
    }
    root.push_back( AppendData( blob ) );
    if ( DAMAGE_ROOT_TOO_SMALL == damage )
        root.resize( 2 );
    UInt64 rootPosition = AppendGroup( root );

    memcpy( &m_out[ 0 ], "Ogawa", 5 );
    m_out[ 5 ] = DAMAGE_NOT_FROZEN == damage ? 0x00 : 0xFF;
    m_out[ 6 ] = 0x00;
    m_out[ 7 ] = 0x01;
    if ( DAMAGE_ROOT_OUTSIDE == damage )
        rootPosition = m_out.size() + 100;
    for ( UInt32 b=0; b<8; ++b )
        m_out[ 8 + b ] = (UInt8) ( ( rootPosition >> ( 8 * b ) ) & 0xFF );

    switch ( damage )
    {
        case DAMAGE_SIGNATURE : m_out[ 0 ] = 'X'; break;
        case DAMAGE_HDF5      : { const UInt8 hdf[ 4 ] = { 0x89, 'H', 'D', 'F' }; memcpy( &m_out[ 0 ], hdf, 4 ); break; }
        case DAMAGE_TRUNCATED : m_out.resize( m_out.size() / 2 ); break;
        case DAMAGE_TOO_SHORT : m_out.resize( 8 ); break;
        default : break;
    }
    bytes = m_out;
}

/*-------------------------------------------------------------------------*/

bool
CTestAbcBuilder::BuildToFile( const CORE::CString& relativePath, EDamage damage )
{
    vector< UInt8 > bytes;
    Build( bytes, damage );
    return WriteWorkFile( relativePath, &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/
