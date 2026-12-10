#include "include.h"

void phipq_ac_binning(int run_N=000000, TString Target="C", int Hadron_pid=211, TString type="data"){
    ROOT::EnableImplicitMT();

    //hadron selection
    TString hadron;
    if (Hadron_pid==211){hadron="pion";}
    else if (Hadron_pid==-211){hadron="pion_minus";}
    else if (Hadron_pid==2212){hadron="proton";}
    else if (Hadron_pid==321){hadron="kaon";}
    //in case a pid not valid in given, give a message and end macro
    else {
        cout<<"PID not valid"<<endl;
        return;}

    //Transform input run number to Tstring with correct number of digits
    TString run_N_str = TString::Format("%06d", run_N);

    //Output root file for histograms
    TString output_location;
    if      (run_location=="own_pc"){output_location="output_"+fwd_rec+"/"+torus_pol+"/"+type+"/"+detector+"/"+Target+"/"+run_N_str;}
    else if (run_location=="farm"){output_location="/volatile/clas12/antorad/rge/MR_analysis/"+type+"/pass1/"+torus_pol+"/"+fwd_rec+"/"+detector+"/"+Target+"/"+run_N_str;}
    TFile *output = new TFile(output_location+"/data_phipq_binned_"+hadron+".root","RECREATE");

    //Get TNtuple input created from simple_plots
    TString input_location;
    if      (run_location=="own_pc"){input_location="output_"+fwd_rec+"/"+torus_pol+"/"+type+"/"+detector+"/"+Target+"/"+run_N_str;}
    else if (run_location=="farm"){input_location="/volatile/clas12/antorad/rge/MR_analysis/"+type+"/pass1/"+torus_pol+"/"+fwd_rec+"/"+detector+"/"+Target+"/"+run_N_str;}
    TFile *input = new TFile(input_location+"/out_clas12.root","READ");
    TNtuple* h_tuple = (TNtuple*)input->Get(hadron+"_ntuple");

    output->cd();

    cout<<"Creating arrays"<<endl;
    // Histogram array
    TH1F* hists_sol[N_Zh][N_Pt2][N_Q2][N_Nu];
    TH1F* hists_liq[N_Zh][N_Pt2][N_Q2][N_Nu];
    for (int i = 0; i < N_Zh; ++i) {
        for (int j = 0; j < N_Pt2; ++j) {
            for (int k = 0; k < N_Q2; ++k) {
                for (int l = 0; l < N_Nu; ++l) {
                    TString name_sol = Form("Data_sol_%i_%i_%i_%i", i, j, k, l);
                    TString name_liq = Form("Data_liq_%i_%i_%i_%i", i, j, k, l);
                    hists_sol[i][j][k][l] = new TH1F(name_sol, name_sol, N_Phi, Phi_bins[0], Phi_bins[N_Phi]);
                    hists_liq[i][j][k][l] = new TH1F(name_liq, name_liq, N_Phi, Phi_bins[0], Phi_bins[N_Phi]);
                }
            }
        }
    }

    //variables neccesaries for binning and cuts 
    Float_t Q2, nu, z_h, p_T2, phi_PQ, targ_type, weight;

    cout<<"Reading input"<<endl;
    //------Read branches with variables needed for cuts and plots------
    h_tuple->SetBranchAddress("Q2",&Q2);
    h_tuple->SetBranchAddress("nu",&nu);
    h_tuple->SetBranchAddress("z_h",&z_h);
    h_tuple->SetBranchAddress("p_T2",&p_T2);
    h_tuple->SetBranchAddress("phi_PQ",&phi_PQ);
    h_tuple->SetBranchAddress("targ_type",&targ_type);
    h_tuple->SetBranchAddress("weight",&weight);

    cout<<"Calculanting bin ranges"<<endl;
    //Ranges and step size per variable
    float Zh_range = Zh_bins[N_Zh]-Zh_bins[0];
    float Zh_step = Zh_range/N_Zh;
    float Pt2_range = Pt2_bins[N_Pt2]-Pt2_bins[0];
    float Pt2_step = Pt2_range/N_Pt2;
    float Q2_range = Q2_bins[N_Q2]-Q2_bins[0];
    float Q2_step = Q2_range/N_Q2;
    float Nu_range = Nu_bins[N_Nu]-Nu_bins[0];
    float Nu_step = Nu_range/N_Nu;

    cout<<"Zh_range: "<<Zh_range<<" - Zh step: "<<Zh_step<<endl;
    cout<<"Pt2_range: "<<Pt2_range<<" - Pt2 step: "<<Pt2_step<<endl;
    cout<<"Q2_range: "<<Q2_range<<" - Q2 step: "<<Q2_step<<endl;
    cout<<"Nu_range: "<<Nu_range<<" - Nu step: "<<Nu_step<<endl;

    cout<<"Cycling though input tuple"<<endl;

    //PIONS
    //Cycle the tuple once and fill histograms
    Long64_t n_entries = h_tuple->GetEntries();
    for (Long64_t i=0;i<n_entries;i++) {
        h_tuple->GetEntry(i);
        //dermine which bin the event belongs to
        int bin_Zh = int((z_h-Zh_bins[0])/Zh_step);
        int bin_Pt2 = int((p_T2-Pt2_bins[0])/Pt2_step);
        int bin_Q2 = int((Q2-Q2_bins[0])/Q2_step);
        int bin_Nu = int((nu-Nu_bins[0])/Nu_step);

        bool valid_bin = (bin_Zh>=0 && bin_Zh<N_Zh && bin_Pt2>=0 && bin_Pt2<N_Pt2 && bin_Q2>=0 && bin_Q2<N_Q2 && bin_Nu>=0 && bin_Nu<N_Nu);

        if      (valid_bin && targ_type==1){hists_liq[bin_Zh][bin_Pt2][bin_Q2][bin_Nu]->Fill(phi_PQ,weight);}
        else if (valid_bin && targ_type==2){hists_sol[bin_Zh][bin_Pt2][bin_Q2][bin_Nu]->Fill(phi_PQ,weight);} 
    }

    cout<<"Saving histograms to disk"<<endl;
    //Save histograms
    for (int i = 0; i < N_Zh; ++i) {
        for (int j = 0; j < N_Pt2; ++j) {
            for (int k = 0; k < N_Q2; ++k) {
                for (int l = 0; l < N_Nu; ++l) {
                    if (Target=="D2" || type=="data") {hists_liq[i][j][k][l]->Write();}
                    if (Target!="D2") {hists_sol[i][j][k][l]->Write();}
                }
            }
        }
    }

	output->Close();
}