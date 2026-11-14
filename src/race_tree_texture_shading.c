#include "drally.h"
#include "drally_structs_free.h"
#include "drmath.h"

	static double tree_shade_ny[75];
	static double tree_shade_nz[75];
	static double tree_shade_nx[75];

// TREES TEXTURES
void race_tree_texture_shading(void){

	double 	d_tmp, vx, vy, vz;
	double 		light_dot, shade;
	int 	i, n, b, a, c;
	int 	*y, *z, *x;
	track_object_t *	objs;

	objs = track_3d_objects;

	n = -1;
	while(++n < NUM_OF_OBJECTS){

		i = -1;
		while(++i < (int)objs[n].PointsN) track_object_vert_count[n][i] = 0;

		i = -1;
		while(++i < (int)objs[n].TrianglesN){

			track_object_vert_count[n][objs[n].IndicesP1[i]]++;
			track_object_vert_count[n][objs[n].IndicesP2[i]]++;
			track_object_vert_count[n][objs[n].IndicesP3[i]]++;
		}

		i = -1;
		while(++i < (int)objs[n].PointsN){

			tree_shade_ny[i] = 0.0;
			tree_shade_nz[i] = 0.0;
			tree_shade_nx[i] = 0.0;
		}

		i = -1;
		while(++i < objs[n].TrianglesN){

			a = objs[n].IndicesP1[i];
			b = objs[n].IndicesP2[i];
			c = objs[n].IndicesP3[i];
			x = objs[n].CONST_X___8;
			y = objs[n].CONST_Y_134;
			z = objs[n].CONST_Z_260;

			vx = (double)(  (y[b]-y[a])*(z[c]-z[a])  -  (y[c]-y[a])*(z[b]-z[a])  );
			vy = (double)(  (z[b]-z[a])*(x[c]-x[a])  -  (z[c]-z[a])*(x[b]-x[a])  );
			vz = (double)(  (x[b]-x[a])*(y[c]-y[a])  -  (x[c]-x[a])*(y[b]-y[a])  )/256.0;

			d_tmp = dRMath_magnitude3(vx, vy, vz);

			if(d_tmp > 256.0){

				vx *= 100.0/d_tmp;
				vy *= 100.0/d_tmp;
				vz *= 100.0/d_tmp;
			}
			else {

				vy = 100.0;
				vz = 100.0;
				vx = 100.0;
			}

			tree_shade_nx[a] += vx;
			tree_shade_nx[b] += vx;
			tree_shade_nx[c] += vx;
			tree_shade_ny[a] += vy;
			tree_shade_ny[b] += vy;
			tree_shade_ny[c] += vy;
			tree_shade_nz[a] += vz;
			tree_shade_nz[b] += vz;
			tree_shade_nz[c] += vz;
		}

		i = -1;
		while(++i < objs[n].PointsN){

			if((int)track_object_vert_count[n][i] >= 1){

				tree_shade_ny[i] /= (double)(int)track_object_vert_count[n][i];
				tree_shade_nx[i] /= (double)(int)track_object_vert_count[n][i];
				tree_shade_nz[i] /= (double)(int)track_object_vert_count[n][i];
			}

			d_tmp = dRMath_magnitude3(tree_shade_nx[i], tree_shade_ny[i], tree_shade_nz[i]);
			if(d_tmp < 1.0) d_tmp = 1.0;

			tree_shade_nx[i] *= 100.0/d_tmp;
			tree_shade_ny[i] *= 100.0/d_tmp;
			tree_shade_nz[i] *= 100.0/d_tmp;

			d_tmp = dRMath_magnitude3(tree_shade_nx[i], tree_shade_ny[i], tree_shade_nz[i]);
			if(d_tmp < 1.0){
				
				tree_shade_nx[i] += 1.0;
				d_tmp = dRMath_magnitude3(tree_shade_nx[i], tree_shade_ny[i], tree_shade_nz[i]);
			}

			light_dot = -10.0*tree_shade_nx[i]-10.0*tree_shade_ny[i]-15.0*tree_shade_nz[i];	// normal . light (-10,-10,-15)
			shade = light_dot/(d_tmp*dRMath_sqrt(126.0));

			if(shade <= 0.0) shade = light_dot/(d_tmp*dRMath_sqrt(425.0));

			track_object_vert_count[n][i] = (int)(3.0*(1.0+shade));
		}
	}
}
