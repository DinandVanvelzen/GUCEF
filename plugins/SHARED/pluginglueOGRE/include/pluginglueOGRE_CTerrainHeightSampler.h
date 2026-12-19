/*
 *  pluginglueOGRE: The height and normal of a terrain on the CPU, from its raw samples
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINHEIGHTSAMPLER_H
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINHEIGHTSAMPLER_H

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/**
 *  The surface of a terrain on the CPU: its height and unit normal at a point of the local space of the terrain (metres, Y up,
 *  column c at x = c * spacing, row r at z = r * spacing), from the raw 16 bit samples of the heights file. The surface is the
 *  bilinear patch of the four samples of the quad that holds the point, so it is continuous over the quad borders. Reads the
 *  samples and the scalars of the definition that it is made with and holds no copy: both have to outlive the sampler and stay
 *  unchanged while it is in use, which makes it safe to use from several threads.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CTerrainHeightSampler
{
    public:

    CTerrainHeightSampler( void );

    /** The grid is 'columns' by 'rows' samples; height = bias + scale * sample; 'samples' has columns * rows entries or the sampler covers nothing */
    CTerrainHeightSampler( const UInt16* samples, UInt32 columns, UInt32 rows, Float32 heightScale, Float32 heightBias, Float32 spacing );

    /** The sampler of the whole grid of a definition */
    CTerrainHeightSampler( const CTerrainDefinition& definition, const GUCEF::vector< UInt16 >& samples );

    /** Whether the point is inside the grid: 0 .. (columns - 1) * spacing along x and 0 .. (rows - 1) * spacing along z */
    bool IsInside( Float32 x, Float32 z ) const;

    /** The height at the point; false outside of the grid */
    bool GetHeight( Float32 x, Float32 z, Float32& height ) const;

    /** The height and the unit normal of the bilinear patch at the point; false outside of the grid */
    bool GetSurface( Float32 x, Float32 z, Float32& height, Float32 normal[ 3 ] ) const;

    /** The height of the sample at a column and row, clamped to the grid; the bias when the sampler covers nothing */
    Float32 GetSampleHeight( Int32 column, Int32 row ) const;

    UInt32 GetColumns( void ) const;
    UInt32 GetRows( void ) const;
    Float32 GetSpacing( void ) const;

    /** The signature of CGrassScatter::THeightSampler: 'user' is a CTerrainHeightSampler */
    static bool GetSurfaceOf( void* user, Float32 x, Float32 z, Float32& height, Float32 normal[ 3 ] );

    private:

    const UInt16* m_samples;
    UInt32 m_columns;
    UInt32 m_rows;
    Float32 m_scale;
    Float32 m_bias;
    Float32 m_spacing;
};

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINHEIGHTSAMPLER_H ? */
