#include "MatchPoints.h"

Matrix<double> MatchPoints(Matrix<double> &IniPts, Matrix<double> &FinPts, char *method, bool displ) {
	std::cerr<<"COMPUTING MATCHING ... m will be computed"<<std::endl;
	//PARAMETERS
	int frac = 1;
	double T_init = 0.5, T_finalfac = 500;
	Matrix<double> corresp, c, d, TransformedPoints(IniPts.getNumOfRows(), IniPts.getNumOfCols());
	//std::cerr<<"Calling cMix with IniPts:\n"<<IniPts<<"\nFinPts:\n"<<FinPts<<std::endl;
	cMix(IniPts, FinPts, frac, T_init, T_finalfac, displ, method, c, d, TransformedPoints, 1, corresp);
	std::cerr<<"\nPoint matching done..."<<std::endl;
	return TransformedPoints;
}

Point3D* MatchPoints(Point3D *PointsI, Point3D *PointsF, int numPoints, char *method, bool displ) {
	std::cerr<<"COMPUTING MATCHING ... m will be computed"<<std::endl;
	Matrix<double> IniPts(numPoints,3), FinPts(numPoints,3);
	for(int i=0; i<numPoints; i++) {
		IniPts[i][0] = PointsI[i].x;
		IniPts[i][1] = PointsI[i].y;
		IniPts[i][2] = PointsI[i].z;
		
		FinPts[i][0] = PointsF[i].x;
		FinPts[i][1] = PointsF[i].y;
		FinPts[i][2] = PointsF[i].z;
	}
	//PARAMETERS
	int frac = 1;
	double T_init = 0.5, T_finalfac = 500;
	Matrix<double> corresp, c, d, TransformedPoints(IniPts.getNumOfRows(), IniPts.getNumOfCols());
	//std::cerr<<"Calling cMix with IniPts:\n"<<IniPts<<"\nFinPts:\n"<<FinPts<<std::endl;
	cMix(IniPts, FinPts, frac, T_init, T_finalfac, displ, method, c, d, TransformedPoints, 1, corresp);
	std::cerr<<"\nPoint matching done..."<<std::endl;
	Point3D *result = new Point3D[numPoints];
	for(int i=0; i<numPoints; i++) {
		result[i].x = TransformedPoints[i][0];
		result[i].y = TransformedPoints[i][1];
		result[i].z = TransformedPoints[i][2];
	}
	return result;
}

clifford* MatchPoints(clifford *PointsI, clifford *PointsF, int numPoints, char *method, bool displ) {
	std::cerr<<"COMPUTING MATCHING ... m will be computed"<<std::endl;
	Matrix<double> IniPts(numPoints,3), FinPts(numPoints,3);
	for(int i=0; i<numPoints; i++) {
		IniPts[i][0] = PointsI[i].v[1];
		IniPts[i][1] = PointsI[i].v[2];
		IniPts[i][2] = PointsI[i].v[3];
		
		FinPts[i][0] = PointsF[i].v[1];
		FinPts[i][1] = PointsF[i].v[2];
		FinPts[i][2] = PointsF[i].v[3];
	}	
	//PARAMETERS
	int frac = 1;
	double T_init = 0.5, T_finalfac = 500;
	Matrix<double> corresp, c, d, TransformedPoints(IniPts.getNumOfRows(), IniPts.getNumOfCols());
	//std::cerr<<"Calling cMix with IniPts:\n"<<IniPts<<"\nFinPts:\n"<<FinPts<<std::endl;
	cMix(IniPts, FinPts, frac, T_init, T_finalfac, displ, method, c, d, TransformedPoints, 1, corresp);
	std::cerr<<"\nPoint matching done..."<<std::endl;	
	clifford *result = new clifford[numPoints];
	for(int i=0; i<numPoints; i++) {
		result[i].v[1] = TransformedPoints[i][0];
		result[i].v[2] = TransformedPoints[i][1];
		result[i].v[3] = TransformedPoints[i][2];
	}
	return result;

}

/** SECOND OPTION OF THE 3 FIRST FUNCTIONS **/

Matrix<double> MatchPoints(Matrix<double> &IniPts, Matrix<double> &FinPts, char *method, bool displ, Matrix<double> &affine, Matrix<double> &nonaffine, bool c_m_flag, Matrix<double> &corresp) {
	std::cerr<<"COMPUTING MATCHING";
	if(c_m_flag) std::cerr<<"... m will be computed"<<std::endl;
		else	std::cerr<<"... m wont be computed"<<std::endl;
	//PARAMETERS
	int frac = 1;
	double T_init = 0.5, T_finalfac = 500;
	Matrix<double> c, d, TransformedPoints(IniPts.getNumOfRows(), IniPts.getNumOfCols());
	//std::cerr<<"Calling cMix with IniPts:\n"<<IniPts<<"\nFinPts:\n"<<FinPts<<std::endl;
	cMix(IniPts, FinPts, frac, T_init, T_finalfac, displ, method, c, d, TransformedPoints, c_m_flag, corresp);
	std::cerr<<"\nPoint matching done..."<<std::endl;
	affine = c;	nonaffine = d;
	return TransformedPoints;
}

Point3D* MatchPoints(Point3D *PointsI, Point3D *PointsF, int numPoints, char *method, bool displ, Matrix<double> &affine, Matrix<double> &nonaffine, bool c_m_flag, Matrix<double> &corresp) {
	std::cerr<<"COMPUTING MATCHING";
	if(c_m_flag) std::cerr<<"... m will be computed"<<std::endl;
		else	std::cerr<<"... m wont be computed"<<std::endl;
	Matrix<double> IniPts(numPoints,3), FinPts(numPoints,3);
	for(int i=0; i<numPoints; i++) {
		IniPts[i][0] = PointsI[i].x;
		IniPts[i][1] = PointsI[i].y;
		IniPts[i][2] = PointsI[i].z;
		
		FinPts[i][0] = PointsF[i].x;
		FinPts[i][1] = PointsF[i].y;
		FinPts[i][2] = PointsF[i].z;
	}
	//PARAMETERS
	int frac = 1;
	double T_init = 0.5, T_finalfac = 500;
	Matrix<double> c, d, TransformedPoints(IniPts.getNumOfRows(), IniPts.getNumOfCols());
	//std::cerr<<"Calling cMix with IniPts:\n"<<IniPts<<"\nFinPts:\n"<<FinPts<<std::endl;
	cMix(IniPts, FinPts, frac, T_init, T_finalfac, displ, method, c, d, TransformedPoints, c_m_flag, corresp);
	std::cerr<<"\nPoint matching done..."<<std::endl;
	affine = c;	nonaffine = d;
	Point3D *result = new Point3D[numPoints];
	for(int i=0; i<numPoints; i++) {
		result[i].x = TransformedPoints[i][0];
		result[i].y = TransformedPoints[i][1];
		result[i].z = TransformedPoints[i][2];
	}
	return result;
}

clifford* MatchPoints(clifford *PointsI, clifford *PointsF, int numPoints, char *method, bool displ, Matrix<double> &affine, Matrix<double> &nonaffine, bool c_m_flag, Matrix<double> &corresp) {
	std::cerr<<"COMPUTING MATCHING";
	if(c_m_flag) std::cerr<<"... m will be computed"<<std::endl;
		else	std::cerr<<"... m wont be computed"<<std::endl;
	Matrix<double> IniPts(numPoints,3), FinPts(numPoints,3);
	for(int i=0; i<numPoints; i++) {
		IniPts[i][0] = PointsI[i].v[1];
		IniPts[i][1] = PointsI[i].v[2];
		IniPts[i][2] = PointsI[i].v[3];
		
		FinPts[i][0] = PointsF[i].v[1];
		FinPts[i][1] = PointsF[i].v[2];
		FinPts[i][2] = PointsF[i].v[3];
	}	
	//PARAMETERS
	int frac = 1;
	double T_init = 0.5, T_finalfac = 500;
	Matrix<double> c, d, TransformedPoints(IniPts.getNumOfRows(), IniPts.getNumOfCols());
	//std::cerr<<"Calling cMix with IniPts:\n"<<IniPts<<"\nFinPts:\n"<<FinPts<<std::endl;
	cMix(IniPts, FinPts, frac, T_init, T_finalfac, displ, method, c, d, TransformedPoints, c_m_flag, corresp);
	std::cerr<<"\nPoint matching done..."<<std::endl;	
	affine = c;	nonaffine = d; 
	clifford *result = new clifford[numPoints];
	for(int i=0; i<numPoints; i++) {
		result[i].v[1] = TransformedPoints[i][0];
		result[i].v[2] = TransformedPoints[i][1];
		result[i].v[3] = TransformedPoints[i][2];
	}
	return result;

}


Matrix<clifford> MatchPoints(Matrix<clifford> &SpheresI, Matrix<clifford> &SpheresF, char *method, bool displ, Matrix<double> &affine, Matrix<double> &nonaffine, bool c_m_flag, Matrix<double> &corresp) {
	std::cerr<<"COMPUTING MATCHING (4) [REMEMBER: spheres MUST be in 5D representation as 1-vectors (not dual as 4-vectors) ]";
	if(c_m_flag) std::cerr<<"... m will be computed"<<std::endl;
		else	std::cerr<<"... m wont be computed"<<std::endl;
			
	int numPoints1=SpheresI.getNumOfRows(), numPoints2=SpheresF.getNumOfRows();
	std::cerr<<"el numero de esferas que llegan a matchpoints es "<<numPoints1<<" y "<<numPoints2<<std::endl;
	Matrix<double> IniPts(numPoints1,5), FinPts(numPoints2,5);
	for(int i=0; i<numPoints1; i++) {
		IniPts[i][0] = SpheresI[i][0].v[1];
		IniPts[i][1] = SpheresI[i][0].v[2];
		IniPts[i][2] = SpheresI[i][0].v[3];
		IniPts[i][3] = SpheresI[i][0].v[4];
		IniPts[i][4] = SpheresI[i][0].v[5];
	}
	for(int i=0; i<numPoints2; i++) {	
		FinPts[i][0] = SpheresF[i][0].v[1];
		FinPts[i][1] = SpheresF[i][0].v[2];
		FinPts[i][2] = SpheresF[i][0].v[3];
		FinPts[i][3] = SpheresF[i][0].v[4];
		FinPts[i][4] = SpheresF[i][0].v[5];
	}	
	//PARAMETERS
	int frac = 1;
	double T_init = 0.5, T_finalfac = 500;
	Matrix<double> c, d, TransformedPoints(IniPts.getNumOfRows(), IniPts.getNumOfCols());
	//std::cerr<<"******************************************************************************"<<std::endl;
	//std::cerr<<"******************************************************************************"<<std::endl;
	//std::cerr<<"******************************************************************************"<<std::endl;
	//std::cerr<<"Calling cMix with IniPts:\n"<<IniPts<<"\nFinPts:\n"<<FinPts<<std::endl;
	//std::cerr<<"******************************************************************************"<<std::endl;
	//std::cerr<<"******************************************************************************"<<std::endl;
	//std::cerr<<"******************************************************************************"<<std::endl;
	cMix(IniPts, FinPts, frac, T_init, T_finalfac, displ, method, c, d, TransformedPoints, c_m_flag, corresp);
	std::cerr<<"\nPoint matching done..."<<std::endl;
	affine = c;	nonaffine = d; 
	Matrix<clifford> result(numPoints1, 1);
	for(int i=0;i<numPoints1; i++) {
		result[i][0] = TransformedPoints[i][0]*e1 + TransformedPoints[i][1]*e2 + TransformedPoints[i][2]*e3 + TransformedPoints[i][3]*e4 + TransformedPoints[i][4]*e5;
	}

	return result;
	
}



/****************************************************************************************/
/************** IMPLEMENTATION OF "ROBUST POINT MATCHING" ALGORITHM *********************/
/************** for reference, see "A new point matching algorithm  *********************/
/************** for non-rigid registration"; Haili Chui; Univ of Florida ****************/
/****************************************************************************************/

void cMix(Matrix<double> &IniPts, Matrix<double> &FinPts, int frac, double T_init, double T_finalfac, bool displ, char *method, Matrix<double> &c, Matrix<double> &d, Matrix<double> &TransformedPts, bool c_m_flag, Matrix<double> &corresp) {
	//std::cerr<<"Begining cMix "<<std::endl;//with IniPts:\n"<<IniPts<<"\nFinPts:\n"<<FinPts<<std::endl;
	//Init control parameters
	int perT_maxit = 5; //, relax_matrix = 1;
	double anneal_rate =0.93;
	double lamda1_init =1, lamda2_init=0.01;
	//Preparing points
	Matrix<double> X,Y,Z;
	X = IniPts;	Y = FinPts;	Z = IniPts;
	//std::cerr<<"X=IniPts?\nX=\n"<<X<<"Y=FinPts?\nY=\n"<<Y<<std::endl;
	double sigma = 1;
	double k_sigma;  //double k_sigma = 0;  
	//Added to implement ICP
	char *icp = new char[10];
	sprintf(icp, "icp");
	if(strcmp(method, icp)==0) {
		k_sigma = 3;  //std::cerr<<"ICP--k_sigma=3"<<std::endl;
	}
	else {
		k_sigma = 0;  //std::cerr<<"NO icp--k_sigma=0"<<std::endl;
	}
	//end added to implement ICP
	
	//Init
	int xmax = X.getNumOfRows(), dim = X.getNumOfCols();
	int ymax = Y.getNumOfRows(); //, tmp = Y.getNumOfCols();
	//int zmax = Z.getNumOfRows(), tmpz = Z.getNumOfCols();
	//Init m (correspondences)
	Matrix<double> m(xmax,ymax); 
	m.setOnes();
	m=m/(xmax*ymax);
	int *index = new int[xmax]; //array to put the index of the maximum in array
	Matrix<double> xtemp;
	xtemp = X.extract(0,0,xmax,1);
	//double T0 = MeschachIntf::Max(X.extract(0,0,xmax,1), index);
	double T0 = MeschachIntf::Max(xtemp, index);
	T0 = T0*T0;
	double moutlier = 1/(sqrt(T0)*exp(-1));
	Matrix<double> m_outliers_row(1,ymax); m_outliers_row.setOnes(); m_outliers_row=m_outliers_row*moutlier;
	Matrix<double> m_outliers_col(xmax,1); m_outliers_col.setOnes(); m_outliers_col=m_outliers_col*moutlier;
	Matrix<double> t(2,1); t.setZero();
	//double s=1;
	Matrix<double> c_tps(xmax ,dim+1); c_tps.setZero(); 
	Matrix<double> d_tps(dim+1,dim+1); d_tps = d_tps.Id(dim+1, dim+1); 
	Matrix<double> w(xmax+dim+1, dim); w.setZero();
	
	//added to implement icp
	if(strcmp(method, icp)==0) {
		perT_maxit = 2;    //std::cerr<<"ICP--perT_maxit=1"<<std::endl;
	}
	//end added to implement icp
	
	//Annealing procedure
	double T = T_init, T_final = T_init / T_finalfac;
	std::cerr<<"Begining annealing procedure with T="<<T<<", and T_final="<<T_final<<" using method: "<<method<<"\n[";
	Matrix<double> VX = X, VY = Y;
	int it_total=1;
	bool flag_stop=false;
	double lamda1,lamda2; //I'm not sure if is it correct declaration here
	while(flag_stop!=1) {
		for(int i=1; i<perT_maxit; i++) {
			//Given vx, y, update m (only if c_m_flag=1)
			if(c_m_flag) {
				m = cMixCalcM(VX,Y,T,method,m_outliers_row,m_outliers_col,it_total,k_sigma);
			}else {
				m = m.Id(xmax,ymax);
			}
			//Given m, update transformation
			Matrix<double> onesvec(1,dim); onesvec.setOnes();
			//std::cerr<<"Actually VY=\n"<<VY<<", and it'll be recomputed with m:\n"<<m<<std::endl;
			VY = (m * Y).DivElemWise((((m.T()).sum()).T())*onesvec);
			//std::cerr<<"VY has been recalculated using m ...VY:\n"<<VY<<std::endl;
			
			lamda1 = lamda1_init * X.length() * T;
			//std::cerr<<"lamda1 = "<<lamda1_init<<" * "<<X.length()<<" * "<<T<<" = "<<lamda1<<std::endl;
			lamda2 = lamda2_init * X.length() * T;
			//std::cerr<<"lamda2 = "<<lamda2_init<<" * "<<X.length()<<" * "<<T<<" = "<<lamda2<<std::endl;
			
			cMixCalcTransformation(lamda1, lamda2, sigma, X, VY, Z, c_tps, d_tps);
			VX = cMixWarpPts(X,Z,c_tps,d_tps,w,sigma);
		}
		T = T * anneal_rate;
		//Should it stop?
		if(T<T_final) flag_stop=true;
		//std::cerr<<method<<", T="<<T<<", lamda1="<<lamda1<<", lamda2="<<lamda2<<std::endl;
		std::cerr<<"#";
		if(displ || flag_stop) {
			//std::cerr<<"Aqui se deberian desplegar los datos"<<std::endl;
			TransformedPts = VX;
			//DrawMatrixOfPoints(VX,ColorRGB(255,255,255),3);
			//std::cerr<<"\nThe final matrix of correspondences is:\n"<<m<<std::endl;
		}
	};
	//end of annealing; return outputs c and d; the output TransformedPoints has been calculated up
	c = c_tps; d = d_tps;
	corresp = m;
	std::cerr<<"]"<<std::endl;
}

Matrix<double> cMixCalcM(Matrix<double> &VX, Matrix<double> &Y, double T, char *method, Matrix<double> m_outliers_row, Matrix<double> m_outliers_col, int it_total, double k_sigma) {
//std::cerr<<"Begining cMixCalcM"<<std::endl;
	int xmax = VX.getNumOfRows(), dim = VX.getNumOfCols();
	int ymax = Y.getNumOfRows();
	dim = Y.getNumOfCols();
	double dist_threshold = 0;
	//std::cerr<<"xmax, ymax, dim : "<<xmax<<" "<<ymax<<" "<<dim<<std::endl;
	Matrix<double> m(xmax,ymax);
	char *icp = new char[10];
	sprintf(icp, "icp");
	if(strcmp(method, icp)==0) {
		//std::cerr<<"ICP---calling cMixCalcMICP"<<std::endl;
		m = cMixCalcMICP(VX, Y, k_sigma, dist_threshold);
		Matrix<double> randnmatrix(xmax,ymax); randnmatrix.setRandN();
		m = m + randnmatrix * (1/xmax) * 0.001;
		return m;
	}
	else { //std::cerr<<"NO FUE ICP..."<<std::endl;
		bool mixt=(method[0]=='m'&&method[1]=='i'&&method[2]=='x'&&method[3]=='t'&&method[4]=='u'&&method[5]=='r'&&method[6]=='e');
		if(mixt) { //std::cerr<<"Method is mixture"<<std::endl;
			//Given v=transformed(x), update m
			Matrix<double> y_tmp(xmax,ymax);
			y_tmp.setZero();
			Matrix<double> ones1(1,ymax), ones2(xmax,1); 
			ones1.setOnes(); ones2.setOnes();
			//std::cerr<<"proceding to compute y_tmp"<<std::endl;
			for(int it_dim=0; it_dim<dim; it_dim++) {	
				y_tmp = y_tmp + (VX.extract(0,it_dim,VX.getNumOfRows(),1) * ones1 - ones2 * (Y.extract(0,it_dim,Y.getNumOfRows(),1)).T()).Pow2ElemWise();
			}
			//std::cerr<<"y_tmp has been computed"<<std::endl;
			Matrix<double> m_tmp(xmax,ymax);
			m_tmp = (-y_tmp/T).ExpElemWise() * (1/sqrt(T)); 
			//std::cerr<<"m_tmp has begining to be computed"<<std::endl;
			// I HAVE A PROBLEM: how da'fucking would I to obtain a "normal random"????!!!!
			Matrix<double> randnmatrix(xmax,ymax); randnmatrix.setRandN();  //temporary unavailable
			//std::cerr<<"RANDNMATRIX:"<<randnmatrix<<std::endl;
			m_tmp =  m_tmp + randnmatrix * (1/xmax) * 0.001;
			//std::cerr<<"m_tmp has finished been computed"<<std::endl;
			m = m_tmp;
			//std::cerr<<"m = m_tmp"<<std::endl;
			
			//normalize accross the outliers as well
			Matrix<double> sy = m.sum() + m_outliers_row;
			m = m.DivElemWise(ones2 * sy);
			//std::cerr<<"normalize accross the outliers as well"<<std::endl;
			return m;
		}
		else {  //std::cerr<<"NO FUE MIXTURE... "<<std::endl;
			bool rpm = (method[0]=='r'&&method[1]=='p'&&method[2]=='m');
			if(rpm) {
				//Given v=transformed(x), update m
				Matrix<double> y_tmp(xmax,ymax);
				y_tmp.setZero();
				Matrix<double> ones1(1,ymax), ones2(xmax,1); 
				ones1.setOnes(); ones2.setOnes();
				
				for(int it_dim=0; it_dim<dim; it_dim++) {	
					y_tmp = y_tmp + (VX.extract(0,it_dim,VX.getNumOfRows(),1) * ones1 - ones2 * (Y.extract(0,it_dim,Y.getNumOfRows(),1)).T()).Pow2ElemWise();
				}
				Matrix<double> m_tmp(xmax,ymax);
				m_tmp = (-y_tmp/T).ExpElemWise();
				// I HAVE A PROBLEM: how da'fucking would I to obtain a "normal random"????!!!!
				Matrix<double> randnmatrix(xmax,ymax); randnmatrix.setRandN();  //temporary unavailable
				//std::cerr<<"RANDNMATRIX:"<<randnmatrix<<std::endl;
				m_tmp =  m_tmp + randnmatrix * (1/xmax) * 0.001;
				m = m_tmp;
				
				//double normalization, but keep outlier entries constant
				double moutlier = 1/xmax * 0.1;
				m_outliers_row = ones1 * moutlier;
				m_outliers_col = ones2 * moutlier;
				
				cMixNormalizeM(m, m_outliers_row, m_outliers_col);
				return m;
			}
		}	

	}
	//std::cerr<<"SALIENDO DE CALC_M... SIN CALCULAR M"<<std::endl;
	return m;
}


void cMixCalcTransformation(double lamda1, double lamda2, double sigma, Matrix<double> &X, Matrix<double> &VY, Matrix<double> &Z, Matrix<double> &c_tps, Matrix<double> &d_tps) {
	//std::cerr<<"Begining cMixCalcTransformation "<<std::endl; //with X:\n"<<X<<"\nVY:\n"<<VY<<"\nZ\n"<<Z<<std::endl;
	//the only one transformation type is tps, so call inmediatly;
	//other types are not implemented
	ctps_gen(X, VY, lamda1, lamda2, c_tps, d_tps);
}


Matrix<double> cMixWarpPts(Matrix<double> &X, Matrix<double> &Z, Matrix<double> &c_tps, Matrix<double> &d_tps, Matrix<double> &w, double sigma) {
//std::cerr<<"Begining cMixWarpPts"<<std::endl;
	Matrix<double> res(X.getNumOfRows(), X.getNumOfCols());
	res = ctps_warp_pts(X,Z,c_tps,d_tps);
	return res;
}


void cMixNormalizeM(Matrix<double> &m, Matrix<double> &m_outlier_row, Matrix<double> &m_outlier_col) {
//std::cerr<<"Begining cMixNormalizeM"<<std::endl;
	//Parameters
	double norm_threshold = 0.05;
	int norm_maxit = 10;
	int xmax = m.getNumOfRows(), ymax = m.getNumOfCols();
	int norm_it = 0;
	Matrix<double> ones1(1,ymax), ones2(xmax,1); 
	ones1.setOnes(); ones2.setOnes();
	while(1>0) {
		//Row normalization
		Matrix<double> sx = ((m.T()).sum()).T() + m_outlier_col;  //outliers changed to outlier
		m = m.DivElemWise(sx * ones1);
		m_outlier_col = m_outlier_col.DivElemWise(sx);
		
		//Column normalization
		Matrix<double> sy = m.sum() + m_outlier_row;  //outliers changed to outlier
		m = m.DivElemWise(ones2 * sy);
		m_outlier_row = m_outlier_row.DivElemWise(sy);
		
		//Time to quit?		Matrix<double> err = ((sx+(-1)).T() * (sx+(-1)) + (sy+(-1)) * (sy+(-1)).T()) / (sx.length() + sy.length());
		//err[0][0] because it's suppoused the upper operation returns a double
		if(err[0][0]<(norm_threshold*norm_threshold)) return;
		//run out of time
		norm_it++;
		if(norm_it >= norm_maxit) return;
	}
	return;
}


void ctps_gen(Matrix<double> &X, Matrix<double> &Y, double lamda1, double lamda2, Matrix<double> &c_tps, Matrix<double> &d_tps) {
	//std::cerr<<"Begining ctps_gen with X:\n"<<X<<"\nY:\n"<<Y<<std::endl;
	//std::cerr<<"Begining ctps_gen "<<std::endl;
	int n = X.getNumOfRows(), dim = X.getNumOfCols();
	Matrix<double> ones1(n,1); ones1.setOnes();
	Matrix<double> newX = ones1; newX.insertCol(1,X);
	dim = Y.getNumOfCols();	//int m = Y.getNumOfRows();
	Matrix<double> newY = ones1; newY.insertCol(1,Y);
	Matrix<Tcomp> K(newX.getNumOfRows(), newX.getNumOfRows()); //newX.getNumOfCols()); 
	K = ctps_gen_k(newX, newX);
	//std::cerr<<"Returning of calc of K; size(K): "<<K.getNumOfRows()<<","<<K.getNumOfCols()<<std::endl;
	Matrix<double> Q1(newX.getNumOfRows(), newX.getNumOfCols()), Q2(newX.getNumOfRows(), newX.getNumOfRows() - newX.getNumOfCols());
	Matrix<double> R(newX.getNumOfCols(), newX.getNumOfCols());//newX.getNumOfRows(), newX.getNumOfCols());
	ctps_gen_qr(newX, Q1, Q2, R);
	ctps_gen_cd_regularized(lamda1,lamda2,Q1,Q2,R,K,newY, c_tps, d_tps);

}


Matrix<double> ctps_gen_k(Matrix<double> &x, Matrix<double> &z) {
	//std::cerr<<"Begining ctps_gen_k"<<std::endl;
	//Format
	int n = x.getNumOfRows(), M = x.getNumOfCols(), m = z.getNumOfRows();
	int dim = M-1;
	Matrix<double> K(n,m); K.setZero();
	Matrix<double> ones1(1,m), ones2(n,1); 
	ones1.setOnes(); ones2.setOnes();
	
	for(int i=1; i<dim; i++) {
		Matrix<double> tmp = (x.extract(0,i,x.getNumOfRows(),1) * ones1 - ones2 * (z.extract(0,i,z.getNumOfRows(),1)).T());
		tmp = tmp.Pow2ElemWise();
		K = K + tmp;
	}
	//std::cerr<<"K has been calculated. Size:"<<K.getNumOfRows()<<","<<K.getNumOfCols()<<std::endl;
	K = -(K.sqrtElemWise());
	//std::cerr<<"K has been calculated. Size:"<<K.getNumOfRows()<<","<<K.getNumOfCols()<<std::endl;
	return K;
}


void ctps_gen_qr(Matrix<double> &A, Matrix<double> &Q1, Matrix<double> &Q2, Matrix<double> &R) {
	//std::cerr<<"Begining ctps_gen_qr with A:\n"<<A<<std::endl;
	//std::cerr<<"Begining ctps_gen_qr "<<std::endl;
	int n = A.getNumOfRows(), M = A.getNumOfCols();
	Matrix<double> Q(n,n), R1(n,M);
	MeschachIntf::QRF(A,Q,R1);
	//std::cerr<<"QR(A):\n"<<Q<<"\n"<<R1<<std::endl;
	//std::cerr<<"BEFORE: Size of Q1:("<<Q1.getNumOfRows()<<","<<Q1.getNumOfCols()<<")"<<std::endl;
	Q1 = Q.extract(0,0,n,M);	
	//std::cerr<<"AFTER: Size of Q1:("<<Q1.getNumOfRows()<<","<<Q1.getNumOfCols()<<")"<<std::endl;
	//std::cerr<<"BEFORE: Size of Q2:("<<Q2.getNumOfRows()<<","<<Q2.getNumOfCols()<<")"<<std::endl;	
	Q2 = Q.extract(0,M,n,n-M);	
	//std::cerr<<"AFTER: Size of Q2:("<<Q2.getNumOfRows()<<","<<Q2.getNumOfCols()<<")"<<std::endl;
	//std::cerr<<"QR decomposition:\nQ1=\n"<<Q1<<"\nQ2=\n"<<Q2<<"\nQ=\n"<<Q<<"\nR=\n"<<R1<<std::endl;
	//Matrix<double> R2 = 
	R = R1.extract(0,0,M,M); //R2;
	//std::cerr<<"Finaly, R=\n"<<R<<std::endl;
	//std::cerr<<"Returning the next matrices:\nQ1:\n"<<Q1<<"\nQ2:\n"<<Q2<<"\nR:\n"<<R<<std::endl;
}


void ctps_gen_cd_regularized(double lamda1, double lamda2, Matrix<double> &Q1, Matrix<double> &Q2, Matrix<double> &R, Matrix<double> &K, Matrix<double> &Y, Matrix<double> &c_tps, Matrix<double> &d_tps) {
	//std::cerr<<"Begining ctps_gen_cd_regularized"<<std::endl;
	int n = Y.getNumOfRows(), M = Y.getNumOfCols(), dim = M-1;
	Matrix<double> eye(n-M, n-M); eye = eye.Id(n-M,n-M);
	//std::cerr<<"size of K:"<<K.getNumOfRows()<<","<<K.getNumOfCols()<<std::endl;
	//std::cerr<<"size of Q2:"<<Q2.getNumOfRows()<<","<<Q2.getNumOfCols()<<std::endl;
	//std::cerr<<"size of Y:"<<Y.getNumOfRows()<<","<<Y.getNumOfCols()<<std::endl;
	//std::cerr<<"Calc of gamma"<<std::endl;
	Matrix<double> gamma = (Q2.T() * K * Q2 + lamda1*eye).inv() * Q2.T() * Y;
	//std::cerr<<"gamma has been calculated:\n"<<gamma<<std::endl;
	c_tps = Q2 * gamma;
	//std::cerr<<"C_TPS:\n"<<c_tps<<std::endl;
	Matrix<double> eye2(R.length(), R.length()); eye2 = eye2.Id(R.length(), R.length());
	//std::cerr<<"Calculating A..."<<std::endl;
	Matrix<double> A = (R.T() * R + lamda2 * eye2).inv() * (R.T() * Q1.T() * (Y - K * Q2 * gamma) - R.T() * R);
	//std::cerr<<"A has been calculated, resulting A:\n"<<A<<std::endl;
	Matrix<double> eye3(dim+1,dim+1); eye3 = eye3.Id(dim+1,dim+1);
	//std::cerr<<"calculating d_tps=A+eye3; eye3:\n"<<eye3<<std::endl;
	d_tps = A + eye3;
	//std::cerr<<"D_TPS:\n"<<d_tps<<std::endl;
}

//pts and x are actually the same set
	//pts1							pts					x					c						d
Matrix<double> ctps_warp_pts(Matrix<double> &X, Matrix<double> &Z, Matrix<double> &c_tps, Matrix<double> &d_tps) {
	//std::cerr<<"Begining ctps_warp_pts"<<std::endl;
	int dim1 = d_tps.getNumOfRows(); //, dim2 = d_tps.getNumOfCols();
	Matrix<double> pts, K;
	if(dim1>1) {
		int n = X.getNumOfRows(), dim = X.getNumOfCols();
		Matrix<double> ones1(n,1); ones1.setOnes();
		Matrix<double> newX = ones1; newX.insertCol(1,X);
		//Matrix<double> newX2 = newX;
		//int m = Z.getNumOfRows(); dim = Z.getNumOfCols();
		//Matrix<double> ones2(m,1); ones2.setOnes();
		//Matrix<double> newY = ones2; newY.insertCol(1,Z);
		K = ctps_gen_k(X,Z);
		//Warp X --> pts
		//std::cerr<<"It'll be multiplied the next matrices:";
		//std::cerr<<"newX("<<newX.getNumOfRows()<<","<<newX.getNumOfCols()<<"), ";
		//std::cerr<<"d_tps("<<d_tps.getNumOfRows()<<","<<d_tps.getNumOfCols()<<")";
		//std::cerr<<"K("<<K.getNumOfRows()<<","<<K.getNumOfCols()<<")";
		//std::cerr<<"c_tps("<<c_tps.getNumOfRows()<<","<<c_tps.getNumOfCols()<<")";
		
		pts = newX * d_tps + K * c_tps;
		pts = pts.extract(0,1,n,dim); //antes tenia dim+1
	}
	return pts;
}


Matrix<double> cMixCalcMICP(Matrix<double> &VX, Matrix<double> &Y, double k_sigma, double &dist_threshold) {
	int which_way = 0;
	bool dist_threshold_flag;
	
	if(k_sigma == 0) {
		dist_threshold_flag = false;
		dist_threshold = 1e10; 
	}
	else {
		dist_threshold_flag = true;
		dist_threshold = 0; 
	}
	int xmax = VX.getNumOfRows(), ymax = Y.getNumOfRows();
	//Find nearest neighbour for each point in X
	//Matrices of indexes
	Matrix<int> M1(xmax,1), M2(xmax,1);
	//MAtrices of distances
	Matrix<double> dist_x(xmax,1), dist_y(ymax,1), dist(xmax+ymax,1);
	M1 = cICP_findneighbours(VX, Y, dist_x);
	M2 = cICP_findneighbours(Y, VX, dist_y);
	
	if(dist_threshold_flag!=0) {
		/*dist = dist_x;
		int row = dist.getNumOfRows();
		dist = dist.insertRow(row, dist_y);*/
		for(int i=0; i<xmax; i++) {
			dist[i][0]      = dist_x[i][0];
			dist[i+xmax][0] = dist_y[i][0];
		}
		int n = dist.length();
		Matrix<double> sum = dist.sum();
		double mean_x = sum[0][0] / n;
		Matrix<double> m_std_dev = dist.stdev();
		double sx = m_std_dev[0][0];
		dist_threshold = mean_x + k_sigma * sx;
	}
	
	Matrix<double> m1(xmax, ymax), m2(xmax, ymax);
	m1.setZero(); m2 = m1;
	for(int i=0; i<xmax; i++) {
		if(dist_x[i][0]>dist_threshold)
			M1[i][0] = -1;
		else
			m1[i][M1[i][0]] = 1;
	}
	for(int i=0; i<xmax; i++) {
		if(dist_x[i][0]>dist_threshold)
			M2[i][0] = -1;
		else
			m2[M2[i][0]][i] = 1;
	}
	
	Matrix<double> m(xmax,ymax);
	
	if(which_way==0)
		m = (m1 + m2)/2;
	else
		if(which_way==1)
			m = m1;
		else
			if(which_way==2)
				m = m2;
	
	return m;
}

Matrix<int> cICP_findneighbours(Matrix<double> &X, Matrix<double> &T, Matrix<double> &distances) {
	int m = X.getNumOfRows(), n = T.getNumOfRows(), dim = T.getNumOfCols();
	Matrix<int> M(m,1); 	
	M.setZero();
	
	// (x-t) matrices	
	Matrix<double> xttmp(n,m); 
	xttmp.setZero();
	Matrix<double> xtmp(n,m), ttmp(n,m), xcol(m,1), tcol(n,1);
	Matrix<double> aux1(n,1), aux2(1,m);
	for(int i=0; i<dim; i++) {
		aux1.setOnes();
		xcol = X.extract(0,i,m,1);
		xtmp = aux1*xcol.T();
		aux2.setOnes();
		tcol = T.extract(0,i,n,1);
		ttmp = tcol*aux2;
		xttmp = xttmp + ((xtmp - ttmp).Pow2ElemWise());
		
	}
	
	int *index = new int[m]; //array to put the index of the minimum in each column
	Matrix<double> min_dist(1,m);  // m = cols of xttmp... each one has a minimum value
	Matrix<int> min_index(1,m);
		
	for(int i=0; i<m; i++) {
		Matrix<double> xttmp_col = xttmp.extract(0,i,n,1);
		min_dist[0][i] = MeschachIntf::Min(xttmp_col, index);
		min_index[0][i]= index[0];
	}
	
	distances = (min_dist.sqrtElemWise()).T();
	M = min_index.T();
	
	return M;
	
}


