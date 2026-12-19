/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CENVQUERYGENERATORDEFINITION_H
#define GUCEF_BEHAVETREE_CENVQUERYGENERATORDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYFLOATVALUE_H
#include "gucefBEHAVETREE_CEnvQueryFloatValue.h"
#define GUCEF_BEHAVETREE_CENVQUERYFLOATVALUE_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYFLOATVALUE_H ? */

#ifndef GUCEF_BEHAVETREE_ETYPES_H
#include "gucefBEHAVETREE_ETypes.h"
#define GUCEF_BEHAVETREE_ETYPES_H
#endif /* GUCEF_BEHAVETREE_ETYPES_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The generator of an option of an environment query: the places the query starts from.
 *  - donut: numberOfRings rings of pointsPerRing points around the center, the rings from innerRadius to outerRadius. The points
 *    of a ring cover the full circle, or the arc of arcAngle degrees around the direction of arcDirection degrees (the angle
 *    from the x axis towards the y axis) when the arc is less than 360 degrees. With the spiral pattern each ring is
 *    turned a little further than the previous one.
 *  - simpleGrid: a square grid in the plane of the center, 2 * gridSize wide, with spaceBetween between the points:
 *    trunc( 2 * gridSize / spaceBetween + 1 ) points on each side.
 *  - onCircle: points on the circle of circleRadius around the center: numberOfPoints of them, or when that is 0 the number
 *    that fits with spaceBetween between them.
 *  - pathingGrid: the simple grid, without the points that have no path from the center, and when pathDistance is
 *    greater than 0 without the points whose path is longer.
 *  - actorsOfClass: the objects of the class className that the world gives.
 *  - currentLocation: the location of the querier.
 *  The defaults are the defaults of the generators of the Unreal Engine.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CEnvQueryGeneratorDefinition
{
    public:

    CEnvQueryGeneratorDefinition( void );

    /** The kind of generator */
    TEnvQueryGeneratorType GetGeneratorType( void ) const;

    void SetGeneratorType( const TEnvQueryGeneratorType value );

    /** The place the points are generated around */
    TEnvQueryContextType GetCenterContext( void ) const;

    void SetCenterContext( const TEnvQueryContextType value );

    /** The center for the context location */
    const MATH::TFloat32Vector3D& GetCenterLocation( void ) const;

    void SetCenterLocation( const MATH::TFloat32Vector3D& value );

    /** Donut: the radius of the inner ring */
    const CEnvQueryFloatValue& GetInnerRadius( void ) const;

    void SetInnerRadius( const CEnvQueryFloatValue& value );

    /** Donut: the radius of the outer ring */
    const CEnvQueryFloatValue& GetOuterRadius( void ) const;

    void SetOuterRadius( const CEnvQueryFloatValue& value );

    /** Donut: the number of rings */
    Int32 GetRingCount( void ) const;

    void SetRingCount( const Int32 value );

    /** Donut: the number of points of a ring */
    Int32 GetPointsPerRing( void ) const;

    void SetPointsPerRing( const Int32 value );

    /** Donut: true when each ring is turned further than the previous one */
    bool IsSpiralPatternUsed( void ) const;

    void SetSpiralPatternUsed( const bool value );

    /** Donut, on circle: the direction of the middle of the arc, in degrees */
    Float32 GetArcDirection( void ) const;

    void SetArcDirection( const Float32 value );

    /** Donut, on circle: the angle of the arc in degrees, 360 for the full circle */
    Float32 GetArcAngle( void ) const;

    void SetArcAngle( const Float32 value );

    /** Grids: half of the width of the grid */
    const CEnvQueryFloatValue& GetGridSize( void ) const;

    void SetGridSize( const CEnvQueryFloatValue& value );

    /** Grids, on circle: the distance between two points */
    const CEnvQueryFloatValue& GetSpaceBetween( void ) const;

    void SetSpaceBetween( const CEnvQueryFloatValue& value );

    /** On circle: the radius of the circle */
    const CEnvQueryFloatValue& GetCircleRadius( void ) const;

    void SetCircleRadius( const CEnvQueryFloatValue& value );

    /** On circle: the number of points, 0 to derive it from the space between the points */
    Int32 GetNumberOfPoints( void ) const;

    void SetNumberOfPoints( const Int32 value );

    /** Pathing grid: the longest path of a point, 0 for any */
    const CEnvQueryFloatValue& GetPathDistance( void ) const;

    void SetPathDistance( const CEnvQueryFloatValue& value );

    /** Actors of class: the class of the objects */
    const CString& GetClassName( void ) const;

    void SetClassName( const CString& value );


    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CEnvQueryGeneratorDefinition& other ) const;

    bool operator!=( const CEnvQueryGeneratorDefinition& other ) const;

    private:

    TEnvQueryGeneratorType m_generatorType;
    TEnvQueryContextType m_centerContext;
    MATH::TFloat32Vector3D m_centerLocation;
    CEnvQueryFloatValue m_innerRadius;
    CEnvQueryFloatValue m_outerRadius;
    Int32 m_ringCount;
    Int32 m_pointsPerRing;
    bool m_spiralPatternUsed;
    Float32 m_arcDirection;
    Float32 m_arcAngle;
    CEnvQueryFloatValue m_gridSize;
    CEnvQueryFloatValue m_spaceBetween;
    CEnvQueryFloatValue m_circleRadius;
    Int32 m_numberOfPoints;
    CEnvQueryFloatValue m_pathDistance;
    CString m_className;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CENVQUERYGENERATORDEFINITION_H ? */
