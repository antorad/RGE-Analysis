#include "include.h"

TCanvas plot_same_canvas_inb(TH1D* h_mr[3], TString out_file_name, TString var){
    //canvas
    TCanvas *canvas= new TCanvas("canvas","canvas",1000,600);
    canvas->cd();
    canvas->SetGrid();

    //Normalize distributions
    h_mr[0]->Scale(1.0/h_mr[0]->Integral());
    h_mr[1]->Scale(1.0/h_mr[1]->Integral());
    h_mr[2]->Scale(1.0/h_mr[2]->Integral());

    //set range on y axis for each case
    double maxY = std::max({
    h_mr[0]->GetMaximum(),
    h_mr[1]->GetMaximum(),
    h_mr[2]->GetMaximum()
    });
    h_mr[0]->GetYaxis()->SetRangeUser(0, maxY*1.1);

    //Set axis names
    h_mr[0]->GetYaxis()->SetTitle("Normalized Entries");
    h_mr[0]->GetXaxis()->SetTitle(var);

    //set colors
    h_mr[0]->SetLineColor(1);
    h_mr[1]->SetLineColor(2);
    h_mr[2]->SetLineColor(4);

    //draw plots without horizontal error bars
    h_mr[0]->Draw("HIST");
    h_mr[1]->Draw("HISTsame");
    h_mr[2]->Draw("HISTsame");

    //Draw legens in the top right corner
    TLegend* legend = new TLegend(0.75, 0.75, 0.9, 0.9);
    legend->AddEntry(h_mr[0], "Data", "l");
    legend->AddEntry(h_mr[1], "Acc", "l");
    legend->AddEntry(h_mr[2], "Thrown", "l");
    legend->Draw("same");

    //Save final plot as pdf
    canvas->SaveAs(out_file_name+".png");

    if (var=="pi_pt2_d2" || var=="pim_pt2_d2" || var=="pi_pt2_sol" || var=="pim_pt2_sol"){
        h_mr[0]->SetMinimum(0.00000001);
        canvas->SetLogy();
        canvas->SaveAs(out_file_name+"_log.png");
    }

    return canvas;
}

void plot_data_simul_comapare(){
    gStyle->SetOptStat(0);

    //output directory
    TString output_location = "output_"+fwd_rec+"/"+torus_pol;
    TString out_file_name;
    TString var;

    //array for files and inputs
    TString vars_to_plot[28] = {"e_vz_d2", "e_w2_d2", "e_q2_d2", "e_nu_d2", "e_phi_d2", "e_x_b_d2",
                                "pi_zh_d2", "pi_pt2_d2", "pi_phi_d2", "pi_phi_PQ_d2",
                                "pim_zh_d2", "pim_pt2_d2", "pim_phi_d2", "pim_phi_PQ_d2",
                                "e_vz_sol", "e_w2_sol", "e_q2_sol", "e_nu_sol", "e_phi_sol", "e_x_b_sol",
                                "pi_zh_sol", "pi_pt2_sol", "pi_phi_sol", "pi_phi_PQ_sol",
                                "pim_zh_sol", "pim_pt2_sol", "pim_phi_sol", "pim_phi_PQ_sol"};
    //TString Target[5] = {"C", "Al", "Cu", "Sn", "Pb"};
    TH1D* histo[5];

    TFile* data_input_files_inb;
    TFile* acc_sol_input_files_inb;
    TFile* thrown_sol_input_files_inb;
    TFile* acc_d2_input_files_inb;
    TFile* thrown_d2_input_files_inb;


    data_input_files_inb  = new TFile(output_location+"/data/"+detector+"/C/020150/out_clas12.root","READ");
    acc_sol_input_files_inb   = new TFile(output_location+"/acc/"+detector+"/C/000012/out_clas12.root","READ");
    thrown_sol_input_files_inb = new TFile(output_location+"/thrown/"+detector+"/C/000012/out_clas12.root","READ");
    acc_d2_input_files_inb   = new TFile(output_location+"/acc/"+detector+"/D2/000011/out_clas12.root","READ");
    thrown_d2_input_files_inb = new TFile(output_location+"/thrown/"+detector+"/D2/000011/out_clas12.root","READ");

   for (int v=0; v<14; v++){
       var = vars_to_plot[v];
       histo[0]=(TH1D*)data_input_files_inb->Get(var);
       histo[1]=(TH1D*)acc_d2_input_files_inb->Get(var);
       histo[2]=(TH1D*)thrown_d2_input_files_inb->Get(var);

       out_file_name = "plots/data_simul/data_simul_"+var;
       plot_same_canvas_inb(histo, out_file_name, var);
   }

   for (int v=14; v<28; v++){
       var = vars_to_plot[v];
       histo[0]=(TH1D*)data_input_files_inb->Get(var);
       histo[1]=(TH1D*)acc_sol_input_files_inb->Get(var);
       histo[2]=(TH1D*)thrown_sol_input_files_inb->Get(var);

       out_file_name = "plots/data_simul/data_simul_"+var;
       plot_same_canvas_inb(histo, out_file_name, var);
   }

    //Binning for AC
    TFile* data_input_files_ac  = new TFile(output_location+"/data/"+detector+"/C/data_binned_pion.root","READ");
    TFile* acc_input_files_ac   = new TFile(output_location+"/acc/"+detector+"/C/data_binned_pion.root","READ");
    TFile* thrown_input_files_ac = new TFile(output_location+"/thrown/"+detector+"/C/data_binned_pion.root","READ");

    TH2F* data_bin = (TH2F*)data_input_files_ac->Get("Data_sol_1_0_1");
    TH2F* acc_bin = (TH2F*)acc_input_files_ac->Get("Data_sol_1_0_1");
    TH2F* thrown_bin = (TH2F*)thrown_input_files_ac->Get("Data_sol_1_0_1");

    TCanvas *canvas= new TCanvas("canvas","canvas",1000,600);
    canvas->cd();

    data_bin->Draw("COLZtext");
    data_bin->SetTitle("Data");
    data_bin->GetXaxis()->SetTitle("#nu");
    data_bin->GetYaxis()->SetTitle("Q^{2}");
    canvas->SaveAs("plots/data_sol_nu_q2.png");

    acc_bin->Draw("COLZtext");
    acc_bin->SetTitle("Reconstructed Simulation");
    acc_bin->GetXaxis()->SetTitle("#nu");
    acc_bin->GetYaxis()->SetTitle("Q^{2}");
    canvas->SaveAs("plots/acc_sol_nu_q2.png");

    thrown_bin->Draw("COLZtext");
    thrown_bin->SetTitle("Reconstructed Generated");
    thrown_bin->GetXaxis()->SetTitle("#nu");
    thrown_bin->GetYaxis()->SetTitle("Q^{2}");
    canvas->SaveAs("plots/thrown_sol_nu_q2.png");

    TH2F* corr_data_bin = (TH2F*)data_bin->Clone();
    corr_data_bin->Multiply(thrown_bin);
    corr_data_bin->Divide(acc_bin);

    corr_data_bin->Draw("COLZtext");
    corr_data_bin->SetTitle("Data Corrected");
    canvas->SaveAs("plots/data_corr_sol_nu_q2.png");

//    //After cuts
//    for (int v=0; v<28; v++){
//        var = vars_to_plot[v];
//        for (int i = 0; i < 5; ++i){
//            data_input_files_inb  = new TFile(output_location+"/data/"+detector+"/"+Target[i]+"/out_clas12.root","READ");
//            acc_input_files_inb   = new TFile(output_location+"/acc/"+detector+"/"+Target[i]+"/out_clas12.root","READ");
//            thrown_input_files_inb = new TFile(output_location+"/thrown/"+detector+"/"+Target[i]+"/out_clas12.root","READ");
//
//            histo[0]=(TH1D*)data_input_files_inb->Get(var);
//            histo[1]=(TH1D*)acc_input_files_inb->Get(var);
//            histo[2]=(TH1D*)thrown_input_files_inb->Get(var);
//
//            out_file_name = "output_"+fwd_rec+"/"+torus_pol+"/data_simul_"+Target[i]+"_"+var;
//            plot_same_canvas_inb(histo, out_file_name, var);
//        }
//    }
//
//    for (int v=0; v<5; v++){
//        var = "raw_"+vars_to_plot[v];
//        for (int i = 0; i < 5; ++i){
//            data_input_files_inb  = new TFile(output_location+"/data/"+detector+"/"+Target[i]+"/out_clas12.root","READ");
//            acc_input_files_inb   = new TFile(output_location+"/acc/"+detector+"/"+Target[i]+"/out_clas12.root","READ");
//            thrown_input_files_inb = new TFile(output_location+"/thrown/"+detector+"/"+Target[i]+"/out_clas12.root","READ");
//
//            histo[0]=(TH1D*)data_input_files_inb->Get(var);
//            histo[1]=(TH1D*)acc_input_files_inb->Get(var);
//            histo[2]=(TH1D*)thrown_input_files_inb->Get(var);
//
//            out_file_name = "output_"+fwd_rec+"/"+torus_pol+"/data_simul_"+Target[i]+"_"+var;
//            plot_same_canvas_inb(histo, out_file_name, var);
//        }
//    }

}