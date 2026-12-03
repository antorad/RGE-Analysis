#include "include.h"

void phipq_ac_corr(TString Target="C", int Hadron_pid=211){
    ROOT::EnableImplicitMT(); //To run with multithreads (idk if it works)

    //hadron selection
    TString hadron;
    if (Hadron_pid==211){hadron="pion";}
    else if (Hadron_pid==-211){hadron="pion_minus";}
    else if (Hadron_pid==2212){hadron="proton";}
    else if (Hadron_pid==321){hadron="kaon";}
    //in case a pid not valid in given, give a message and end macro
    else {
        cout<<"PID not valid"<<endl;
        return;
    }

////////////////////////////////////////////////////////////////////////
//////////               INPUT AND OUTPUT FILES               //////////
////////////////////////////////////////////////////////////////////////
    cout<<"------------------------------------------------------------"<<endl;

    //DATA
    //Get hadron and electron histograms from root file created with create_multibinning
    TFile *input_data = new TFile("output_"+fwd_rec+"/"+torus_pol+"/data/"+detector+"/"+Target+"/data_phipq_binned_"+hadron+".root","READ");

    //ACCEPTED
    //hadrons
    TFile *input_acc_sol = new TFile("output_"+fwd_rec+"/"+torus_pol+"/acc/"+detector+"/"+Target+"/data_phipq_binned_"+hadron+".root","READ");
    TFile *input_acc_liq = new TFile("output_"+fwd_rec+"/"+torus_pol+"/acc/"+detector+"/D2/data_phipq_binned_"+hadron+".root","READ");

    //THROWN
    //hadrons
    TFile *input_thr_sol = new TFile("output_"+fwd_rec+"/"+torus_pol+"/thrown/"+detector+"/"+Target+"/data_phipq_binned_"+hadron+".root","READ");
    TFile *input_thr_liq = new TFile("output_"+fwd_rec+"/"+torus_pol+"/thrown/"+detector+"/D2/data_phipq_binned_"+hadron+".root","READ");

    //OUTPUT file
    TString output_dir = "output_"+fwd_rec+"/"+torus_pol+"/AC_MR/"+detector+"/"+Target;
    std::string command = std::string("mkdir -p ") + output_dir.Data();
    gSystem->Exec(command.c_str());
    TFile *output = new TFile(output_dir+"/ac_phi_pq_"+hadron+".root","RECREATE");

////////////////////////////////////////////////////////////////////////
//////////            HADRON ACEPTANCE CORRECTION             //////////
////////////////////////////////////////////////////////////////////////
    cout<<"------------------------------------------------------------"<<endl;
    cout<<"Calculating hadron acceptance correction"<<endl;

    //Phi_PQ histograms
    TH1D *h_liq_data, *h_liq_acc, *h_liq_thr, *h_liq_corr, *h_liq_correction;
    TH1D *h_sol_data, *h_sol_acc, *h_sol_thr, *h_sol_corr, *h_sol_correction;

    //Open output file to save root stuff in it
    output->cd();

    //Loop over variables
    int PhiCounter;
    for (int ZhCounter = 0; ZhCounter < N_Zh; ZhCounter++) {
        for (int Pt2Counter = 0; Pt2Counter < N_Pt2; Pt2Counter++) {
            for (int Q2Counter = 0; Q2Counter < N_Q2; Q2Counter++) {
                for (int NuCounter = 0; NuCounter < N_Nu; NuCounter++) {

                //Obtain histos from file
                cout<<"********************* New hadron BIN *******************"<<endl;
                cout<<"Getting histos: "<<Form("%i_%i_%i_%i", ZhCounter, Pt2Counter, Q2Counter, NuCounter)<<endl;
                //Data histos
                h_liq_data = (TH1D*)input_data->Get(Form("Data_liq_%i_%i_%i_%i", ZhCounter, Pt2Counter, Q2Counter, NuCounter));
                h_sol_data = (TH1D*)input_data->Get(Form("Data_sol_%i_%i_%i_%i", ZhCounter, Pt2Counter, Q2Counter, NuCounter));
                //Accepted histos
                h_liq_acc = (TH1D*)input_acc_liq->Get(Form("Data_liq_%i_%i_%i_%i", ZhCounter, Pt2Counter, Q2Counter, NuCounter));
                h_sol_acc = (TH1D*)input_acc_sol->Get(Form("Data_sol_%i_%i_%i_%i", ZhCounter, Pt2Counter, Q2Counter, NuCounter));
                //Thrown histos
                h_liq_thr = (TH1D*)input_thr_liq->Get(Form("Data_liq_%i_%i_%i_%i", ZhCounter, Pt2Counter, Q2Counter, NuCounter));
                h_sol_thr = (TH1D*)input_thr_sol->Get(Form("Data_sol_%i_%i_%i_%i", ZhCounter, Pt2Counter, Q2Counter, NuCounter));

                //acceptance correction factors calculation
                //LIQUID TARGET
                h_liq_corr = (TH1D*)h_liq_data->Clone();
                h_liq_correction = (TH1D*)h_liq_thr->Clone();
                h_liq_corr->Sumw2();
                h_liq_correction->Sumw2();
                h_liq_correction->Divide(h_liq_acc);
                h_liq_corr->Multiply(h_liq_correction);

                //SOLID TARGET
                h_sol_corr = (TH1D*)h_sol_data->Clone();
                h_sol_correction = (TH1D*)h_sol_thr->Clone();
                h_sol_corr->Sumw2();
                h_sol_correction->Sumw2();
                h_sol_correction->Divide(h_sol_acc);
                h_sol_corr->Multiply(h_sol_correction);

                //*** check what to do if the histogram or bin is empty or *** 

                //Save histograms into output file
                h_liq_corr->Write(Form("Data_liq_ac_corr_%i_%i_%i_%i", ZhCounter, Pt2Counter, Q2Counter, NuCounter));
                h_sol_corr->Write(Form("Data_sol_ac_corr_%i_%i_%i_%i", ZhCounter, Pt2Counter, Q2Counter, NuCounter));
                }
            }
        }
    }
    output->Close();
}